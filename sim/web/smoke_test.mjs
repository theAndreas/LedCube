// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A smoke test of the simulator's WebAssembly in Node.js, as sim/web/build.sh
// runs it: that the functions of sim/exports.h are there and do what the page
// asks of them. What they compute is tested on the host, in test/unit/sim/
// and test/multi_unit/sim/.
//
//   node sim/web/smoke_test.mjs build/web/simulator.mjs

import { pathToFileURL } from 'node:url';

const ROWS = 64;

let failed = 0;
function check(passed, what) {
  console.log(`${passed ? 'pass' : 'FAIL'} ${what}`);
  if (!passed) {
    failed += 1;
  }
}

const [modulePath] = process.argv.slice(2);
const { default: createSimulator } = await import(pathToFileURL(modulePath).href);
const simulator = await createSimulator();

function look() {
  const pointer = simulator._SimulatorLook();
  return Array.from(simulator.HEAPU8.subarray(pointer, pointer + ROWS));
}

check(typeof simulator._SimulatorSeed === 'function', 'the seed is exported');
simulator._SimulatorSeed(1);
simulator._SimulatorBegin();
check(look().every((row) => row === 0), 'the cube is dark once begun');

simulator._SimulatorAdvance(1000);
check(simulator._SimulatorNow() === 1000, 'the show runs the time it is given');
check(look().some((row) => row !== 0), 'the show lights the cube');

process.exit(failed === 0 ? 0 : 1);
