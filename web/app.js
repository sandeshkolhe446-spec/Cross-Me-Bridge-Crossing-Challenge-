class ArrayQueue {
  constructor(capacity = 50) {
    this.capacity = capacity;
    this.data = new Array(capacity);
    this.frontIdx = 0;
    this.rearIdx = -1;
    this.count = 0;
  }
  isEmpty() { return this.count === 0; }
  isFull() { return this.count === this.capacity; }
  size() { return this.count; }
  clear() { this.frontIdx = 0; this.rearIdx = -1; this.count = 0; }

  enqueue(p) {
    if (this.isFull()) return false;
    this.rearIdx = (this.rearIdx + 1) % this.capacity;
    this.data[this.rearIdx] = { ...p };
    this.count++;
    return true;
  }

  dequeue() {
    if (this.isEmpty()) return null;
    const item = this.data[this.frontIdx];
    this.frontIdx = (this.frontIdx + 1) % this.capacity;
    this.count--;
    return item;
  }

  toArray() {
    const out = [];
    for (let i = 0; i < this.count; i++) {
      out.push(this.data[(this.frontIdx + i) % this.capacity]);
    }
    return out;
  }

  findById(id) {
    return this.toArray().find(p => p.id === id) || null;
  }

  updateById(id, name, isHeavy) {
    for (let i = 0; i < this.count; i++) {
      const idx = (this.frontIdx + i) % this.capacity;
      if (this.data[idx].id === id) {
        this.data[idx].name = name;
        this.data[idx].isHeavy = isHeavy;
        return true;
      }
    }
    return false;
  }

  removeById(id) {
    const arr = this.toArray();
    const pos = arr.findIndex(p => p.id === id);
    if (pos === -1) return null;
    const [removed] = arr.splice(pos, 1);
    this.clear();
    arr.forEach(p => this.enqueue(p));
    return removed;
  }
}

class LinkedStack {
  constructor() {
    this.topNode = null;
    this.count = 0;
  }
  isEmpty() { return this.topNode === null; }
  size() { return this.count; }
  clear() { this.topNode = null; this.count = 0; }

  push(p) {
    this.topNode = { data: { ...p }, next: this.topNode };
    this.count++;
  }

  pop() {
    if (this.isEmpty()) return null;
    const val = this.topNode.data;
    this.topNode = this.topNode.next;
    this.count--;
    return val;
  }

  toArray() {
    const out = [];
    let curr = this.topNode;
    while (curr) {
      out.push(curr.data);
      curr = curr.next;
    }
    return out;
  }
}

const state = {
  queue: new ArrayQueue(),
  stack: new LinkedStack(),
  crossed: [],
  health: 100,
  score: 0,
  bonus: 0,
  moves: 0,
  gameOver: false,
  gameWon: false,
  heavyHandledWithStack: false,
};

const el = id => document.getElementById(id);

function logMsg(msg, type = "") {
  const li = document.createElement("li");
  li.textContent = msg;
  if (type) li.className = type;
  const ul = el("opLog");
  ul.prepend(li);
}

function resetGame() {
  state.queue.clear();
  state.stack.clear();
  state.crossed = [];
  state.health = 100;
  state.score = 0;
  state.bonus = 0;
  state.moves = 0;
  state.gameOver = false;
  state.gameWon = false;
  state.heavyHandledWithStack = false;

  [
    { id: 1, name: "Alice", isHeavy: false },
    { id: 2, name: "Bob", isHeavy: false },
    { id: 3, name: "Chunk", isHeavy: true },
    { id: 4, name: "Diana", isHeavy: false },
    { id: 5, name: "Ethan", isHeavy: false },
    { id: 6, name: "Fiona", isHeavy: false },
    { id: 7, name: "George", isHeavy: false },
  ].forEach(p => state.queue.enqueue(p));

  el("modalOverlay").classList.add("hidden");
  el("bridgeStatusBanner").textContent = "Bridge Ready";
  el("opLog").innerHTML = "";
  logMsg("Game reset with 7 people (P3 Chunk is HEAVY 50%).", "ok");
  render();
}

function makeChip(p, isFront = false) {
  const div = document.createElement("div");
  div.className = "chip" + (p.isHeavy ? " heavy" : "") + (isFront ? " front-tag" : "");
  div.textContent = `P${p.id}: ${p.name}${p.isHeavy ? " (50%)" : " (5%)"}`;
  return div;
}

function render() {
  el("scoreVal").textContent = state.score;
  el("bonusVal").textContent = state.bonus;
  el("movesVal").textContent = state.moves;
  el("healthText").textContent = `${state.health}%`;
  const fill = el("healthBarFill");
  fill.style.width = `${state.health}%`;
  fill.style.background =
    state.health > 50
      ? "linear-gradient(90deg, #22c55e, #4ade80)"
      : state.health > 20
      ? "linear-gradient(90deg, #f59e0b, #fbbf24)"
      : "linear-gradient(90deg, #ef4444, #f87171)";

  const qArr = state.queue.toArray();
  const sArr = state.stack.toArray();

  el("queueSize").textContent = qArr.length;
  el("stackSize").textContent = sArr.length;
  el("crossedCount").textContent = state.crossed.length;

  const qVis = el("queueVisual");
  const lBank = el("leftBankVisual");
  qVis.innerHTML = "";
  lBank.innerHTML = "";
  if (qArr.length === 0) {
    qVis.innerHTML = "<small style='color:#94a3b8'>[EMPTY]</small>";
  } else {
    qArr.forEach((p, idx) => {
      qVis.appendChild(makeChip(p, idx === 0));
      lBank.appendChild(makeChip(p, idx === 0));
    });
  }

  const sVis = el("stackVisual");
  sVis.innerHTML = "";
  if (sArr.length === 0) {
    sVis.innerHTML = "<small style='color:#94a3b8'>[EMPTY - heavy waits here]</small>";
  } else {
    sArr.forEach((p, idx) => sVis.appendChild(makeChip(p, idx === 0)));
  }

  const rBank = el("rightBankVisual");
  rBank.innerHTML = "";
  state.crossed.forEach(p => rBank.appendChild(makeChip(p)));
}

function checkWin() {
  if (state.queue.isEmpty() && state.stack.isEmpty() && state.crossed.length > 0 && !state.gameOver) {
    state.gameWon = true;
    el("modalTitle").textContent = "Victory!";
    el("modalBody").textContent = `Everyone crossed safely! Health: ${state.health}% | Score: ${state.score} + Bonus: ${state.bonus} = ${state.score + state.bonus} in ${state.moves} moves.`;
    el("modalOverlay").classList.remove("hidden");
  }
}

function crossBridge() {
  if (state.gameOver || state.gameWon) return;
  const p = state.queue.dequeue();
  if (!p) {
    logMsg("Waiting queue is empty!", "err");
    return;
  }
  state.moves++;
  const dmg = p.isHeavy ? 50 : 5;
  if (state.health - dmg <= 0) {
    state.health = 0;
    state.gameOver = true;
    el("bridgeStatusBanner").textContent = `COLLAPSED under P${p.id}!`;
    logMsg(`CRASH! P${p.id} (${p.name}) collapsed the bridge!`, "err");
    render();
    el("modalTitle").textContent = "Game Over!";
    el("modalBody").textContent = `The bridge collapsed when P${p.id} (${p.name}) stepped on it. Final Score: ${state.score + state.bonus}`;
    el("modalOverlay").classList.remove("hidden");
    return;
  }
  state.health -= dmg;
  state.crossed.push(p);
  state.score += 100;
  el("bridgeStatusBanner").textContent = `P${p.id} (${p.name}) crossed (-${dmg}%)`;
  logMsg(`DEQUEUE & CROSS: P${p.id} (${p.name}) crossed safely (-${dmg}%).`, "ok");

  if (p.isHeavy && state.heavyHandledWithStack && state.queue.isEmpty()) {
    state.bonus += 150;
    logMsg("BONUS +150! Heavy person crossed last using the stack!", "ok");
  }
  render();
  checkWin();
}

function pushToStack() {
  if (state.gameOver || state.gameWon) return;
  const p = state.queue.dequeue();
  if (!p) {
    logMsg("Waiting queue is empty!", "err");
    return;
  }
  state.stack.push(p);
  state.moves++;
  if (p.isHeavy) {
    state.heavyHandledWithStack = true;
    state.bonus += 50;
    logMsg(`PUSH: Heavy P${p.id} (${p.name}) moved to Stack (+50 bonus).`, "ok");
  } else {
    logMsg(`PUSH: P${p.id} (${p.name}) moved to Stack.`);
  }
  el("bridgeStatusBanner").textContent = `P${p.id} pushed to Stack`;
  render();
}

function popFromStack() {
  if (state.gameOver || state.gameWon) return;
  const p = state.stack.pop();
  if (!p) {
    logMsg("Temporary stack is empty!", "err");
    return;
  }
  state.queue.enqueue(p);
  state.moves++;
  el("bridgeStatusBanner").textContent = `P${p.id} popped to Queue Rear`;
  logMsg(`POP -> ENQUEUE: P${p.id} (${p.name}) returned to rear of Queue.`, "ok");
  render();
}

function moveToRear() {
  if (state.gameOver || state.gameWon) return;
  if (state.queue.size() <= 1) {
    logMsg("Need at least 2 people in queue to move front to rear.", "err");
    return;
  }
  const p = state.queue.dequeue();
  state.queue.enqueue(p);
  state.moves++;
  logMsg(`MOVE TO REAR: P${p.id} (${p.name}) moved to rear.`);
  render();
}

function idExists(id) {
  return (
    !!state.queue.findById(id) ||
    state.stack.toArray().some(p => p.id === id) ||
    state.crossed.some(p => p.id === id)
  );
}

el("btnCross").onclick = crossBridge;
el("btnPush").onclick = pushToStack;
el("btnPop").onclick = popFromStack;
el("btnRear").onclick = moveToRear;
el("btnReset").onclick = resetGame;
el("btnModalReset").onclick = resetGame;

el("btnCreate").onclick = () => {
  const id = parseInt(el("inputId").value, 10);
  const name = el("inputName").value.trim();
  const isHeavy = el("inputWeight").value === "heavy";
  if (!id || id <= 0 || !name) {
    logMsg("CREATE failed: Provide a positive ID and a Name.", "err");
    return;
  }
  if (idExists(id)) {
    logMsg(`CREATE failed: ID ${id} already exists.`, "err");
    return;
  }
  state.queue.enqueue({ id, name, isHeavy });
  state.gameWon = false;
  logMsg(`CREATE: Added P${id} (${name}, ${isHeavy ? "HEAVY" : "NORMAL"}) to Queue.`, "ok");
  render();
};

el("btnRead").onclick = () => {
  const id = parseInt(el("inputId").value, 10);
  if (!id) return logMsg("READ failed: Enter an ID.", "err");
  const q = state.queue.findById(id);
  if (q) return logMsg(`READ: P${q.id} (${q.name}) is in Waiting Queue.`, "ok");
  const s = state.stack.toArray().find(p => p.id === id);
  if (s) return logMsg(`READ: P${s.id} (${s.name}) is in Temporary Stack.`, "ok");
  const c = state.crossed.find(p => p.id === id);
  if (c) return logMsg(`READ: P${c.id} (${c.name}) is on Right Bank (Crossed).`, "ok");
  logMsg(`READ: Person ID ${id} not found.`, "err");
};

el("btnUpdate").onclick = () => {
  const id = parseInt(el("inputId").value, 10);
  const name = el("inputName").value.trim();
  const isHeavy = el("inputWeight").value === "heavy";
  if (!id || !name) return logMsg("UPDATE failed: Provide ID and new Name.", "err");
  if (state.queue.updateById(id, name, isHeavy)) {
    logMsg(`UPDATE: P${id} updated to ${name} (${isHeavy ? "HEAVY" : "NORMAL"}).`, "ok");
    render();
  } else {
    logMsg(`UPDATE failed: P${id} not found in Waiting Queue.`, "err");
  }
};

el("btnDelete").onclick = () => {
  const id = parseInt(el("inputId").value, 10);
  if (!id) return logMsg("DELETE failed: Enter an ID.", "err");
  const removed = state.queue.removeById(id);
  if (removed) {
    logMsg(`DELETE: Removed P${removed.id} (${removed.name}) from Waiting Queue.`, "ok");
    render();
    checkWin();
  } else {
    logMsg(`DELETE failed: P${id} not found in Waiting Queue.`, "err");
  }
};

el("btnDemo").onclick = () => {
  resetGame();
  const steps = [crossBridge, crossBridge, pushToStack, crossBridge, crossBridge, crossBridge, crossBridge, popFromStack, crossBridge];
  steps.forEach((fn, idx) => setTimeout(fn, (idx + 1) * 450));
};

resetGame();
