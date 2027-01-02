// Checks the game descriptions offline: node tools/checks/regions.mjs
// Reads game/include/constants/game_description.h as the compiler would for each build target, and
// compares it with the targets in the Makefile, the map sets in mapjson and the shipped identities.
import { readFileSync } from 'node:fs';
import { pathToFileURL } from 'node:url';

const root = new URL('../../', import.meta.url);
const text = file => readFileSync(new URL(file, root), 'utf8');

const map = /^MAP_\w+$/, integer = /^-?\d+$/, flag = /^(TRUE|FALSE)$/;
export const fields = { GAME_REGION: /^REGION_(?!NONE$|COUNT$)\w+$/, GAME_START_MAP: map, GAME_START_X: integer, GAME_START_Y: integer,
  GAME_START_IN_TRUCK: flag, GAME_START_HEAL: /^HEAL_LOCATION_\w+$/, GAME_DEX_ENDS_AT_DEOXYS: flag, GAME_HAS_CRIES: flag,
  GAME_HAS_TIME_ENCOUNTERS: flag, GAME_HAS_FOLLOWERS: flag, GAME_USES_MACHINE_CLOCK: flag };

// One { define, values } per block, in the order that the compiler tries them.
export function readDescriptions(header) {
  const blocks = [];
  let fallback = false, closed = true;
  for (const line of header.replace(/\/\*[\s\S]*?\*\//g, '').split('\n').map(row => row.split('//')[0].trim())) {
    const start = /^#(if|elif) defined\((\w+)\)$/.exec(line);
    if (start) {
      if ((start[1] === 'if') === blocks.length > 0 || fallback) throw Error('Expected one chain of blocks at ' + start[2]);
      if (blocks.some(block => block.define === start[2])) throw Error('Two blocks for ' + start[2]);
      blocks.push({ define: start[2], values: {} });
      closed = false;
    } else if (line === '#else') {
      fallback = true;
    } else if (/^#endif\b/.test(line)) {
      closed = true;
    } else if (/^#define GAME_/.test(line)) {
      const [, name, value] = /^#define (GAME_\w+)\s+(\S+)$/.exec(line) ?? [];
      if (!name || !blocks.length || fallback || closed) throw Error('Unexpected line: ' + line);
      const { define, values } = blocks.at(-1);
      if (Object.hasOwn(values, name)) throw Error(define + ' sets ' + name + ' twice');
      values[name] = value;
    } else if (/^#(if|elif|undef|include)\b/.test(line)) {
      throw Error('Unexpected line: ' + line);
    }
  }
  if (!blocks.length || !fallback || !/#else\n\s*#error /.test(header)) throw Error('An unknown build must stop at #error');
  return blocks;
}

// The defines that the Makefile gives each target.
export function readTargets(makefile) {
  const targets = {}, value = (part, name) => new RegExp('^\\s*' + name + '\\s*[:?]=\\s*(\\w+)\\s*$', 'm').exec(part)?.[1];
  const [first, ...others] = makefile.split(/^# GBA rom header$/m)[0].split(/^ifeq \(\w+, \$\(or \$\(BUILD\), \$\(MAKECMDGOALS\)\)\)$/m);
  for (const part of [first, ...others]) {
    const name = value(part, 'BUILD_NAME');
    if (!name || Object.hasOwn(targets, name)) throw Error('Missing or repeated build target ' + (name ?? ''));
    targets[name] = { maps: value(part, 'MAP_VERSION') ?? value(first, 'MAP_VERSION'),
      defines: [value(part, 'GAME_VERSION') ?? value(first, 'GAME_VERSION'), value(part, 'REGION_DEFINE')].filter(Boolean) };
  }
  return targets;
}

export function readMapSets(mapjson) {
  const table = /rom_maps = \{([\s\S]*?)\n\};/.exec(mapjson)?.[1] ?? '';
  return Object.fromEntries([...table.matchAll(/^\s*\{"(\w+)",\s*\{"(REGION_\w+)",/gm)].map(m => [m[1], m[2]]));
}

// What each target is. `identities` has { game, saveId, cartridge } for the targets that the site knows.
export function resolve({ blocks, targets, mapSets, identities }) {
  const games = {}, used = new Set();
  for (const [name, { defines, maps }] of Object.entries(targets)) {
    const block = blocks.find(({ define }) => defines.includes(define));
    if (!block) throw Error(name + ' has no description');
    if (used.has(block.define)) throw Error(name + ' shares the description of ' + block.define);
    used.add(block.define);
    for (const [field, valid] of Object.entries(fields)) {
      if (!Object.hasOwn(block.values, field)) throw Error(name + ' has no ' + field);
      if (!valid.test(block.values[field])) throw Error(name + ' has a wrong ' + field + ': ' + block.values[field]);
    }
    const extra = Object.keys(block.values).filter(field => !Object.hasOwn(fields, field));
    if (extra.length) throw Error(name + ' has an unknown field ' + extra.join(', '));
    if (!mapSets[maps]) throw Error(name + ' has no map set ' + maps);
    if (mapSets[maps] !== block.values.GAME_REGION) throw Error(name + ' is set in ' + block.values.GAME_REGION + ' but builds the maps of ' + mapSets[maps]);
    games[name] = { ...block.values, maps, ...identities[name] };
  }
  const unused = blocks.filter(({ define }) => !used.has(define));
  if (unused.length) throw Error('No target uses the description of ' + unused.map(block => block.define).join(', '));
  const unknown = Object.keys(identities).filter(name => !games[name]);
  if (unknown.length) throw Error('No target for the identity of ' + unknown.join(', '));

  // A save belongs to one target: nothing that tells saves apart may be shared, even in one region.
  for (const field of ['game', 'saveId', 'cartridge']) {
    const owners = new Map();
    for (const name of Object.keys(identities)) {
      const value = identities[name][field];
      if (value === undefined) throw Error(name + ' has no ' + field);
      if (owners.has(value)) throw Error(owners.get(value) + ' and ' + name + ' share the ' + field + ' ' + value);
      owners.set(value, name);
    }
  }
  return games;
}

// Sinnoh's map reads every square from the rectangle of its place, so each needs squares of its own.
export function checkPlaces({ regions, map_sections: places }, first) {
  const start = places.findIndex(place => place.id === first), owners = new Map();
  if (start < 0 || !regions.some(region => region.first === first)) throw Error('No region starts at ' + first);
  const next = places.findIndex((place, i) => i > start && regions.some(region => region.first === place.id));
  const own = places.slice(start, next < 0 ? undefined : next);
  for (const { id, x, y, width, height } of own) {
    if (![x, y, width, height].every(Number.isInteger) || x < 0 || y < 0 || width < 1 || height < 1 || x + width > 28 || y + height > 15)
      throw Error(id + ' is outside the region map');
    for (let row = y; row < y + height; row++)
      for (let column = x; column < x + width; column++) {
        const square = column + ', ' + row;
        if (owners.has(square)) throw Error(owners.get(square) + ' and ' + id + ' share the square ' + square);
        owners.set(square, id);
      }
  }
  return own.map(place => place.id);
}

export function readRepository() {
  const { targets } = JSON.parse(text('docs/contracts/targets.json'));
  return { blocks: readDescriptions(text('game/include/constants/game_description.h')), targets: readTargets(text('game/Makefile')),
    mapSets: readMapSets(text('game/tools/mapjson/mapjson.cpp')),
    identities: Object.fromEntries(Object.entries(targets).map(([name, { game, saveId, cartridge }]) => [name, { game, saveId, cartridge }])) };
}

if (process.argv[1] && import.meta.url === pathToFileURL(process.argv[1]).href) {
  try {
    checkPlaces(JSON.parse(text('game/src/data/region_map/region_map_sections.json')), 'MAPSEC_TWINLEAF_TOWN');
    for (const [name, game] of Object.entries(resolve(readRepository())))
      console.log(name + ': ' + game.GAME_REGION + ', starts in ' + game.GAME_START_MAP + ', ' + (game.saveId ?? 'not shipped'));
  } catch (error) {
    console.error(error.message);
    process.exitCode = 1;
  }
}
