// SPDX-License-Identifier: LGPL-2.1-or-later

// Run with the emsdk Node: node contrib/wasm-demo/smoke.cjs [demo-directory]
const assert = require("node:assert/strict");
const path = require("node:path");
const directory = path.resolve(process.argv[2] || "build/wasm-minimal/web-demo");
const create = require(path.join(directory, "FreeCADWebDemo.js"));

(async () => {
  const module = await create({locateFile: file => path.join(directory, file)});
  const run = (action, radius = 0) => JSON.parse(module.command(action, radius));
  const initial = run("state");
  assert.equal(initial.ok, true, initial.error);
  assert.equal(initial.hasCube, false);
  assert.deepEqual(run("fillet", 2), initial);

  const cube = run("cube");
  assert.equal(cube.ok, true, cube.error);
  assert.equal(cube.triangles, 12);
  assert.ok(Math.abs(cube.volume - 8000) < 1e-6);
  assert.ok(cube.positions.every(Number.isFinite));
  assert.deepEqual(run("cube"), cube);
  
  const rounded = run("fillet", 2);
  assert.equal(rounded.ok, true, rounded.error);
  assert.equal(rounded.filleted, true);
  assert.ok(rounded.triangles > cube.triangles);
  assert.ok(rounded.volume > 0 && rounded.volume < cube.volume);
  assert.ok(rounded.positions.every(Number.isFinite));
  
  const updated = run("fillet", 3);
  assert.equal(updated.ok, true, updated.error);
  assert.ok(updated.volume < rounded.volume);
  assert.equal(run("state").volume, updated.volume);
  
  const empty = run("reset");
  assert.equal(empty.hasCube, false);
  assert.equal(empty.volume, 0);
  assert.equal(empty.triangles, 0);
  assert.equal(run("cube").ok, true);

  console.log(`PASS: Part::Box > PartDesign::Fillet > radius update > reset (${rounded.triangles} fillet triangles)`);
  process.exit(0);
})().catch(error => { console.error(error); process.exit(1); });
