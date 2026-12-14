// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The simulator in the browser (roadmap.md V-2): advances the show of the
// WebAssembly by the time that passed, at each frame the browser draws, and
// shows what the cube lit as 512 LEDs in 3D. The cube is turned by dragging
// and zoomed by scrolling. The front, the left and the top are those the
// library names: the front is x = 0, the left y = 0, the top layer z = 7.

import * as THREE from 'three';
import { OrbitControls } from 'three/addons/controls/OrbitControls.js';

import createSimulator from './simulator.mjs';

const SIDE = 8;
const ROWS = SIDE * SIDE;
const VOXELS = ROWS * SIDE;
const CENTER = (SIDE - 1) / 2;
const LED_RADIUS = 0.14;
const LIT = new THREE.Color(0x5ec8ff);
const DARK = new THREE.Color(0x26303c);
const BACKGROUND = new THREE.Color(0x0b0f14);

const simulator = await createSimulator();
// The low 32 bits of the clock, so that the random effects differ from one
// visit to the next.
simulator._SimulatorSeed(Date.now() >>> 0);
simulator._SimulatorBegin();

const container = document.getElementById('cube');
const time = document.getElementById('time');

const scene = new THREE.Scene();
scene.background = BACKGROUND;
const camera = new THREE.PerspectiveCamera(40, 1, 0.1, 100);
// In front of the cube, a little to the right and above.
camera.position.set(6, 6, 15);
const renderer = new THREE.WebGLRenderer({ antialias: true });
renderer.setPixelRatio(window.devicePixelRatio);
container.appendChild(renderer.domElement);
const controls = new OrbitControls(camera, renderer.domElement);
controls.enableDamping = true;

// The voxel at x, y and z: the library's x runs from the front to the back,
// y from the left to the right and z up; three.js's z runs towards the viewer
// and y up.
function voxelIndex(x, y, z) {
  return (z * ROWS) + (y * SIDE) + x;
}

const leds = new THREE.InstancedMesh(
  new THREE.SphereGeometry(LED_RADIUS, 12, 8),
  new THREE.MeshBasicMaterial(),
  VOXELS,
);
const place = new THREE.Matrix4();
for (let z = 0; z < SIDE; z += 1) {
  for (let y = 0; y < SIDE; y += 1) {
    for (let x = 0; x < SIDE; x += 1) {
      place.setPosition(y - CENTER, z - CENTER, CENTER - x);
      leds.setMatrixAt(voxelIndex(x, y, z), place);
      leds.setColorAt(voxelIndex(x, y, z), DARK);
    }
  }
}
scene.add(leds);

// The edges of the cube, so that its shape shows while it is dark.
const edges = new THREE.LineSegments(
  new THREE.EdgesGeometry(new THREE.BoxGeometry(SIDE, SIDE, SIDE)),
  new THREE.LineBasicMaterial({ color: DARK }),
);
scene.add(edges);

function resize() {
  const { clientWidth: width, clientHeight: height } = container;
  renderer.setSize(width, height);
  camera.aspect = width / height;
  camera.updateProjectionMatrix();
}
window.addEventListener('resize', resize);
resize();

// Colors each LED as the rows of a look give it: the row at y and z at
// z * 8 + y, bit x for the voxel at x, as sim/rows.h writes them.
function show(rows) {
  for (let z = 0; z < SIDE; z += 1) {
    for (let y = 0; y < SIDE; y += 1) {
      const row = rows[(z * SIDE) + y];
      for (let x = 0; x < SIDE; x += 1) {
        const lit = ((row >> x) & 1) === 1;
        leds.setColorAt(voxelIndex(x, y, z), lit ? LIT : DARK);
      }
    }
  }
  leds.instanceColor.needsUpdate = true;
}

let last = performance.now();
function frame(now) {
  // Whole milliseconds; the rest counts at the next frame. The time of the
  // first frame may lie before `last`, when the frame began before the page
  // started: none passed, not -1, which the WebAssembly would take as 2^32 - 1.
  const elapsed = Math.max(0, Math.floor(now - last));
  last += elapsed;
  const before = simulator._SimulatorNow();
  simulator._SimulatorAdvance(elapsed);
  // A look only after a refresh at least, as one of less would show some of
  // the layers alone; the frames between keep the look before.
  if (simulator._SimulatorNow() !== before) {
    const pointer = simulator._SimulatorLook();
    show(simulator.HEAPU8.subarray(pointer, pointer + ROWS));
    time.textContent = `${(simulator._SimulatorNow() / 1000).toFixed(1)} s`;
  }
  controls.update();
  renderer.render(scene, camera);
  requestAnimationFrame(frame);
}
requestAnimationFrame(frame);
