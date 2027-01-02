// SPDX-License-Identifier: LGPL-2.1-or-later
importScripts("FreeCADWebDemo.js");

let model;
const ready = createFreeCAD({
  mainScriptUrlOrBlob: new URL("FreeCADWebDemo.js", self.location.href).href,
  print: message => postMessage({type: "log", message}),
  printErr: message => postMessage({type: "log", message}),
}).then(module => {
  model = module;
  const state = JSON.parse(model.command("state", 0));
  if (!state.ok) throw new Error(state.error);
  postMessage({type: "ready", state});
}).catch(error => {
  postMessage({type: "fatal", message: String(error)});
  throw error;
});

onmessage = async ({data}) => {
  try {
    await ready;
    const state = JSON.parse(model.command(data.action, data.radius ?? 0));
    postMessage({type: "result", state});
  } catch (error) {
    postMessage({type: "fatal", message: String(error)});
  }
};
