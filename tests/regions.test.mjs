import { test } from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { checkPlaces, fields, readDescriptions, readMapSets, readRepository, readTargets, resolve } from '../tools/checks/regions.mjs';

// Two made-up regions with one target each. Duo stands for a combined build of two games. They reserve no ID.
const values = { GAME_REGION: 'REGION_TEST', GAME_START_MAP: 'MAP_TEST_ROOM', GAME_START_X: '-1', GAME_START_Y: '4',
  GAME_START_IN_TRUCK: 'FALSE', GAME_START_HEAL: 'HEAL_LOCATION_TEST', GAME_DEX_ENDS_AT_DEOXYS: 'FALSE', GAME_HAS_CRIES: 'TRUE',
  GAME_HAS_TIME_ENCOUNTERS: 'FALSE', GAME_HAS_FOLLOWERS: 'FALSE', GAME_USES_MACHINE_CLOCK: 'FALSE' };
const block = (word, define, more = {}) => '#' + word + ' defined(' + define + ')\n' + Object.entries({ ...values, ...more })
  .filter(([, value]) => value !== null).map(([name, value]) => '    #define ' + name + ' ' + value + ' // Why.\n').join('');
const header = (sun = {}, duo = {}) => block('if', 'DUO', { GAME_REGION: 'REGION_DUO', GAME_START_MAP: 'MAP_TEST_HUT', ...duo }) + block('elif', 'SUN', sun) + '#else\n    #error "None"\n#endif\n';
const pair = { sun: { maps: 'test', defines: ['EMERALD', 'SUN'] }, duo: { maps: 'duo', defines: ['EMERALD', 'DUO'] } };
const identities = { sun: { game: 'sun', saveId: 'sun-v1', cartridge: 90 }, duo: { game: 'duo', saveId: 'duo-v1', cartridge: 91 } };
const input = (more = {}) => ({ blocks: readDescriptions(header()), targets: pair, mapSets: { test: 'REGION_TEST', duo: 'REGION_DUO' }, identities, ...more });

test('a region and a combined build each resolve once, from one description', () => {
  assert.deepEqual(resolve(input()), {
    sun: { ...values, maps: 'test', ...identities.sun },
    duo: { ...values, GAME_REGION: 'REGION_DUO', GAME_START_MAP: 'MAP_TEST_HUT', maps: 'duo', ...identities.duo },
  });
});

test('a missing, wrong, unknown or repeated field is refused by name', () => {
  for (const field of Object.keys(fields)) {
    assert.throws(() => resolve(input({ blocks: readDescriptions(header({ [field]: null })) })), new RegExp('^Error: sun has no ' + field + '$'));
    assert.throws(() => resolve(input({ blocks: readDescriptions(header({ [field]: 'WRONG' })) })), new RegExp('sun has a wrong ' + field + ': WRONG'));
  }
  assert.throws(() => resolve(input({ blocks: readDescriptions(header({}, { GAME_EXTRA: '1' })) })), /duo has an unknown field GAME_EXTRA/);
  assert.throws(() => readDescriptions(header().replace('#elif', '    #define GAME_START_X 5\n#elif')), /DUO sets GAME_START_X twice/);
});

test('targets that share a game, slot or cartridge ID are refused with both names', () => {
  for (const field of ['game', 'saveId', 'cartridge']) {
    const shared = { ...identities, duo: { ...identities.duo, [field]: identities.sun[field] } };
    assert.throws(() => resolve(input({ identities: shared })), new RegExp('sun and duo share the ' + field + ' ' + identities.sun[field]));
    const missing = { ...identities, duo: { ...identities.duo, [field]: undefined } };
    assert.throws(() => resolve(input({ identities: missing })), new RegExp('duo has no ' + field));
  }
});

test('each target has its own description and the maps of its region', () => {
  assert.throws(() => resolve(input({ targets: { ...pair, star: { maps: 'test', defines: ['EMERALD'] } } })), /star has no description/);
  assert.throws(() => resolve(input({ targets: { ...pair, star: { maps: 'test', defines: ['SUN'] } } })), /star shares the description of SUN/);
  assert.throws(() => resolve(input({ targets: { sun: pair.sun }, identities: { sun: identities.sun } })), /No target uses the description of DUO/);
  assert.throws(() => resolve(input({ targets: { sun: pair.sun, duo: { ...pair.duo, maps: 'none' } } })), /duo has no map set none/);
  assert.throws(() => resolve(input({ mapSets: { test: 'REGION_KANTO' } })), /is set in REGION_TEST but builds the maps of REGION_KANTO/);
  assert.throws(() => resolve(input({ identities: { ...identities, star: { game: 'star', saveId: 'star-v1', cartridge: 92 } } })), /No target for the identity of star/);
});

test('a header that the check could misread is refused', () => {
  assert.throws(() => readDescriptions(''), /#error/);
  assert.throws(() => readDescriptions(header().replace('#else\n    #error "None"\n', '')), /#error/);
  assert.throws(() => readDescriptions(header().replace('#elif defined(SUN)', '#elif defined(DUO)')), /Two blocks for DUO/);
  assert.throws(() => readDescriptions(header().replace('#elif', '#endif\n#if')), /one chain/);
  assert.throws(() => readDescriptions(header().replace('#elif defined(SUN)', '#elif SUN')), /Unexpected line/);
  assert.throws(() => readDescriptions(header() + '#define GAME_START_X 1\n'), /Unexpected line/);
});

test('this repository describes every engine target', () => {
  const repository = readRepository(), games = resolve(repository);
  assert.deepEqual(Object.keys(games), ['emerald', 'firered', 'heartgold', 'platinum']);
  assert.deepEqual(repository.targets.heartgold.defines, ['EMERALD', 'HEARTGOLD']);
  assert.deepEqual(repository.targets.platinum.defines, ['EMERALD', 'PLATINUM']);
  assert.deepEqual(Object.values(games).map(game => game.saveId), ['emerald-v8', 'gen1-frlg-v3', undefined, undefined]);
  assert.deepEqual(Object.values(games).map(game => game.GAME_HAS_CRIES), ['TRUE', 'TRUE', 'FALSE', 'FALSE']);
  assert.deepEqual(Object.values(games).map(game => game.GAME_HAS_TIME_ENCOUNTERS), ['FALSE', 'FALSE', 'TRUE', 'FALSE']);
  assert.deepEqual(Object.values(games).map(game => game.GAME_HAS_FOLLOWERS), ['FALSE', 'FALSE', 'TRUE', 'FALSE']);
  assert.deepEqual(Object.values(games).map(game => game.GAME_USES_MACHINE_CLOCK), ['FALSE', 'FALSE', 'TRUE', 'FALSE']);
  assert.throws(() => readTargets('BUILD_NAME ?= one\nifeq (one, $(or $(BUILD), $(MAKECMDGOALS)))\n    BUILD_NAME := one\n'), /repeated build target one/);
  assert.deepEqual(readMapSets('nothing'), {});
});

test('the engine reads the description where a new game starts', () => {
  const source = name => readFileSync(new URL('../game/src/' + name + '.c', import.meta.url), 'utf8');
  for (const [file, used] of [['new_game', ['GAME_START_MAP', 'GAME_START_X', 'GAME_START_Y', 'GAME_START_HEAL', 'GAME_USES_MACHINE_CLOCK']],
    ['overworld', ['GAME_START_IN_TRUCK']], ['pokedex', ['GAME_DEX_ENDS_AT_DEOXYS']]])
    for (const field of used) assert.match(source(file), new RegExp('\\b' + field + '\\b'), file + ' does not use ' + field);
  assert.match(readFileSync(new URL('../game/include/config/pokemon.h', import.meta.url), 'utf8'), /^#define P_CRIES_ENABLED +GAME_HAS_CRIES\b/m);
  assert.match(readFileSync(new URL('../game/include/config/overworld.h', import.meta.url), 'utf8'), /^#define OW_TIME_OF_DAY_ENCOUNTERS +GAME_HAS_TIME_ENCOUNTERS\b/m);
  assert.match(readFileSync(new URL('../game/include/config/overworld.h', import.meta.url), 'utf8'), /^#define OW_FOLLOWERS_ENABLED +GAME_HAS_FOLLOWERS\b/m);
  for (const file of ['new_game', 'overworld', 'pokedex']) assert.doesNotMatch(source(file), /\bIS_HGSS\b/);
});

test('two places of Sinnoh on one square and a place outside the map are refused by name', () => {
  const place = (id, x, y, width = 1, height = 1) => ({ id, name: id, x, y, width, height });
  const check = (...places) => checkPlaces({ regions: [{ first: 'OLD' }, { first: 'A' }], map_sections: [place('OLD', 0, 0), ...places] }, 'A');
  assert.deepEqual(check(place('A', 0, 0, 3), place('B', 3, 0), place('C', 27, 14)), ['A', 'B', 'C']);
  assert.throws(() => check(place('A', 0, 0, 3), place('B', 2, 0)), /^Error: A and B share the square 2, 0$/);
  assert.throws(() => check(place('A', 26, 0, 3)), /A is outside the region map/);
  assert.throws(() => check(place('A', 0, 0), place('B', 0, 13, 1, 3)), /B is outside the region map/);
  assert.throws(() => check(place('A', 0, 0, 0)), /A is outside the region map/);
  assert.throws(() => check(place('B', 0, 0)), /No region starts at A/);
});

test('every place of Sinnoh has squares of its own', () => {
  const sections = JSON.parse(readFileSync(new URL('../game/src/data/region_map/region_map_sections.json', import.meta.url), 'utf8'));
  const places = checkPlaces(sections, 'MAPSEC_TWINLEAF_TOWN');
  assert.ok(places.includes('MAPSEC_SANDGEM_TOWN') && !places.includes('MAPSEC_NEW_BARK_TOWN'));
});
