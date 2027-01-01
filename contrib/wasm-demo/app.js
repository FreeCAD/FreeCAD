// SPDX-License-Identifier: LGPL-2.1-or-later
import * as THREE from "three";
import {OrbitControls} from "three/addons/controls/OrbitControls.js";

const $ = id => document.getElementById(id);

function createViewport() {
  const renderer = new THREE.WebGLRenderer({canvas: $("view"), antialias: true});
  renderer.setPixelRatio(Math.min(devicePixelRatio, 2));
  const width = $("view").clientWidth;
  const height = $("view").clientHeight;
  renderer.setSize(width, height, false);
  const scene = new THREE.Scene();
  scene.background = new THREE.Color(0xe8edf2);
  const camera = new THREE.PerspectiveCamera(40, width / height, 0.1, 2000);
  camera.up.set(0, 0, 1);
  camera.position.set(65, -70, 65);
  const controls = new OrbitControls(camera, renderer.domElement);
  controls.target.set(10, 10, 10);
  controls.update();
  scene.add(new THREE.HemisphereLight(0xffffff, 0x586579, 2.5));
  const light = new THREE.DirectionalLight(0xffffff, 3);
  light.position.set(30, -40, 60);
  scene.add(light);
  const group = new THREE.Group();
  scene.add(group);
  function display(next) {
    while (group.children.length) {
      const child = group.children[0];
      group.remove(child);
      child.geometry.dispose();
      child.material.dispose();
    }
    if (next.positions.length) {
      const geometry = new THREE.BufferGeometry();
      geometry.setAttribute("position", new THREE.Float32BufferAttribute(next.positions, 3));
      geometry.computeVertexNormals();
      group.add(new THREE.Mesh(geometry, new THREE.MeshStandardMaterial({
        color: 0x4498bb, roughness: 0.5, metalness: 0.12, side: THREE.DoubleSide,
      })));
      const edges = new THREE.BufferGeometry();
      edges.setAttribute("position", new THREE.Float32BufferAttribute(next.edges, 3));
      group.add(new THREE.LineSegments(edges, new THREE.LineBasicMaterial({color: 0x193b50})));
    }
  }
  renderer.setAnimationLoop(() => renderer.render(scene, camera));
  return display;
}

function connectFreeCAD(onResult, onError) {
  const worker = new Worker("worker.js");
  worker.onmessage = ({data}) => {
    if (data.type === "log") {
      console.log(data.message);
      return;
    }
    if (data.type === "fatal") {
      onError(data.message);
      return;
    }
    onResult(data.state);
  };
  worker.onerror = event => onError(event.message || "WASM worker failed");
  return (action, radius) => worker.postMessage({action, radius});
}

function startDemo() {
  if (!crossOriginIsolated) throw new Error("Cross-origin isolation is required. Use the supplied server.");
  const display = createViewport();
  const command = connectFreeCAD(next => {
    display(next);
    $("summary").textContent = `${next.triangles} triangles · ${next.volume.toFixed(2)} mm³`;
    for (const id of ["cube", "fillet", "radius", "reset"]) {
      $(id).disabled = false;
    }
  }, console.error);

  function run(action) {
    const radius = Number($("radius").value);
    command(action, radius);
  }
  for (const action of ["cube", "fillet", "reset"]) $(action).onclick = () => run(action);
}

try {
  startDemo();
} catch (error) {
  console.error(error);
}
