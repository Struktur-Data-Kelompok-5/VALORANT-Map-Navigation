// Frontend sederhana: semua data berasal dari backend C++ (Graph dan Singly Linked List).

const $ = (selector) => document.querySelector(selector);

let state = { locations: [], edges: [], history: [] };
let routePath = [];      // hasil DFS terakhir (daftar ID lokasi)
let selectedId = -1;

// ---------- Komunikasi dengan backend ----------
function log(message) {
  const out = $('#output');
  out.textContent += (message || '').trim() + '\n\n';
  out.scrollTop = out.scrollHeight;
}

async function request(path, data) {
  try {
    const options = data === undefined
      ? {}
      : { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(data) };
    const response = await fetch(path, options);
    return await response.json();
  } catch (error) {
    log('Tidak dapat terhubung ke server. Pastikan server.exe sedang berjalan.');
    return null;
  }
}

async function loadState() {
  const result = await request('/api/state');
  if (result) state = result;
  render();
}

// Menjalankan aksi, menampilkan pesan, lalu memperbarui tampilan
async function run(path, data, keepRoute) {
  const result = await request(path, data);
  if (!result) return null;
  log(result.message);
  if (!keepRoute) routePath = [];
  await loadState();
  return result;
}

// ---------- Tampilan ----------
function escapeHtml(text) {
  return text.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;');
}

// Posisi node diatur manual mengikuti pola map Ascent yang disederhanakan: A di atas, Mid di tengah, B di bawah.
const defaultSpots = {
  'attacker spawn': { x: 70, y: 220 },
  'a main': { x: 170, y: 90 },
  'a site': { x: 400, y: 70 },
  'a lobby': { x: 440, y: 150 },
  'mid top': { x: 200, y: 220 },
  'mid courtyard': { x: 340, y: 220 },
  'mid market': { x: 490, y: 260 },
  'b main': { x: 170, y: 355 },
  'b site': { x: 430, y: 360 },
  'defender spawn': { x: 630, y: 220 }
};
// Tempat cadangan untuk lokasi baru yang ditambahkan pengguna
const extraSpots = [
  { x: 345, y: 80 }, { x: 345, y: 370 }, { x: 150, y: 310 },
  { x: 150, y: 130 }, { x: 560, y: 140 }, { x: 560, y: 300 }
];
const spots = {};   // posisi tiap lokasi berdasarkan ID (bisa digeser dengan mouse)

function assignSpots() {
  const ids = state.locations.map((loc) => String(loc.id));
  Object.keys(spots).forEach((key) => { if (!ids.includes(key)) delete spots[key]; });

  state.locations.forEach((loc) => {
    if (spots[loc.id]) return;
    const preset = defaultSpots[loc.name.trim().toLowerCase()];
    if (preset) { spots[loc.id] = { x: preset.x, y: preset.y }; return; }

    const free = extraSpots.find((s) =>
      !Object.values(spots).some((p) => Math.hypot(p.x - s.x, p.y - s.y) < 45));
    spots[loc.id] = free
      ? { x: free.x, y: free.y }
      : { x: 80 + (state.locations.length % 9) * 65, y: 40 };
  });
}

function nodePositions() {
  return spots;
}

function onRoute(a, b) {
  for (let i = 0; i + 1 < routePath.length; i++) {
    if ((routePath[i] === a && routePath[i + 1] === b) ||
        (routePath[i] === b && routePath[i + 1] === a)) return true;
  }
  return false;
}

function drawMap() {
  const pos = nodePositions();
  let svg = '';

  if (state.locations.length === 0) {
    svg += '<text x="350" y="220" fill="#8a96a3" text-anchor="middle" font-size="14">Belum ada lokasi</text>';
  }

  // jalur biasa, lalu jalur hasil DFS di atasnya
  state.edges.forEach(([a, b]) => {
    if (!pos[a] || !pos[b] || onRoute(a, b)) return;
    svg += `<line x1="${pos[a].x}" y1="${pos[a].y}" x2="${pos[b].x}" y2="${pos[b].y}" stroke="#52667a" stroke-width="2"/>`;
  });
  state.edges.forEach(([a, b]) => {
    if (!pos[a] || !pos[b] || !onRoute(a, b)) return;
    svg += `<line x1="${pos[a].x}" y1="${pos[a].y}" x2="${pos[b].x}" y2="${pos[b].y}" stroke="#ff4655" stroke-width="5"/>`;
  });

  state.locations.forEach((loc) => {
    const p = pos[loc.id];
    const index = routePath.indexOf(loc.id);
    let fill = '#233648', stroke = '#7f93a6', width = 2;
    if (index === 0) fill = '#00b9a2';
    else if (index === routePath.length - 1 && index > 0) fill = '#ff4655';
    else if (index > 0) fill = '#f0aa32';
    if (index >= 0) stroke = '#ffffff';
    if (loc.id === selectedId) { stroke = '#ffe04a'; width = 4; }

    svg += `<g class="node" data-id="${loc.id}">` +
      `<circle cx="${p.x}" cy="${p.y}" r="24" fill="${fill}" stroke="${stroke}" stroke-width="${width}"/>` +
      `<text x="${p.x}" y="${p.y + 5}" fill="#fff" font-size="14" font-weight="700" text-anchor="middle">${loc.id}</text>` +
      `<text x="${p.x}" y="${p.y + 44}" fill="#e3e8ee" font-size="13" text-anchor="middle">${escapeHtml(loc.name)}</text>` +
      `</g>`;
  });

  $('#map').innerHTML = svg;
}

function fillSelect(select) {
  const previous = select.value;
  select.innerHTML = '';
  state.locations.forEach((loc) => {
    const option = document.createElement('option');
    option.value = loc.id;
    option.textContent = loc.id + ' - ' + loc.name;
    select.appendChild(option);
  });
  if ([...select.options].some((o) => o.value === previous)) select.value = previous;
}

function drawHistory() {
  const list = $('#historyList');
  list.innerHTML = '';
  state.history.forEach((route) => {
    const item = document.createElement('li');
    item.textContent = route;
    list.appendChild(item);
  });
  $('#historyEmpty').style.display = state.history.length === 0 ? 'block' : 'none';
}

function render() {
  fillSelect($('#selFrom'));
  fillSelect($('#selTo'));
  if ($('#selTo').options.length > 1 && $('#selTo').value === $('#selFrom').value) {
    $('#selTo').selectedIndex = 1;
  }
  assignSpots();
  drawMap();
  drawHistory();
}

// ---------- Tombol ----------
function readNumber(selector, label) {
  const text = $(selector).value.trim();
  const value = Number(text);
  if (text === '' || !Number.isInteger(value)) {
    log(label + ' harus berupa angka.');
    return null;
  }
  return value;
}

function readPair() {
  const from = Number($('#selFrom').value);
  const to = Number($('#selTo').value);
  if (!$('#selFrom').value || !$('#selTo').value) {
    log('Pilih lokasi awal dan tujuan terlebih dahulu.');
    return null;
  }
  return { from, to };
}

$('#btnAddLoc').addEventListener('click', () => {
  const id = readNumber('#locId', 'ID lokasi');
  if (id === null) return;
  run('/api/add-location', { id, name: $('#locName').value.trim() });
});

$('#btnDelLoc').addEventListener('click', () => {
  const id = readNumber('#locId', 'ID lokasi');
  if (id === null) return;
  if (selectedId === id) selectedId = -1;
  run('/api/delete-location', { id });
});

$('#btnSearchLoc').addEventListener('click', async () => {
  const id = readNumber('#locId', 'ID lokasi');
  if (id === null) return;
  await run('/api/search-location', { id }, true);
  const found = state.locations.find((loc) => loc.id === id);
  selectedId = found ? id : -1;
  if (found) $('#locName').value = found.name;
  drawMap();
});

$('#btnListLoc').addEventListener('click', async () => {
  const result = await request('/api/locations');
  if (result) log(result.message);
});

$('#btnAddPath').addEventListener('click', () => {
  const pair = readPair();
  if (pair) run('/api/add-path', { source: pair.from, destination: pair.to });
});

$('#btnDelPath').addEventListener('click', () => {
  const pair = readPair();
  if (pair) run('/api/delete-path', { source: pair.from, destination: pair.to });
});

$('#btnListPath').addEventListener('click', async () => {
  const result = await request('/api/paths');
  if (result) log(result.message);
});

$('#btnNavigate').addEventListener('click', async () => {
  const pair = readPair();
  if (!pair) return;
  const result = await request('/api/navigate', { start: pair.from, destination: pair.to });
  if (!result) return;
  log(result.message);
  routePath = result.path || [];
  await loadState();
});

$('#btnDelHist').addEventListener('click', () => {
  const position = readNumber('#histNo', 'Nomor riwayat');
  if (position === null) return;
  run('/api/delete-history', { position }, true);
});

$('#btnResetHist').addEventListener('click', () => {
  if (confirm('Hapus seluruh riwayat perjalanan?')) run('/api/reset-history', {}, true);
});

// Klik lokasi pada peta untuk memilih, geser untuk memindahkan posisinya
const mapSvg = $('#map');
let dragId = null;
let dragMoved = false;
let dragStart = null;

function svgPoint(event) {
  const point = mapSvg.createSVGPoint();
  point.x = event.clientX;
  point.y = event.clientY;
  return point.matrixTransform(mapSvg.getScreenCTM().inverse());
}

mapSvg.addEventListener('pointerdown', (event) => {
  const node = event.target.closest('.node');
  if (!node) return;
  dragId = Number(node.dataset.id);
  dragMoved = false;
  dragStart = { x: event.clientX, y: event.clientY };
  mapSvg.setPointerCapture(event.pointerId);
});

mapSvg.addEventListener('pointermove', (event) => {
  if (dragId === null) return;
  if (Math.hypot(event.clientX - dragStart.x, event.clientY - dragStart.y) > 4) dragMoved = true;
  if (!dragMoved) return;
  const p = svgPoint(event);
  spots[dragId] = {
    x: Math.min(670, Math.max(30, p.x)),
    y: Math.min(400, Math.max(30, p.y))
  };
  drawMap();
});

mapSvg.addEventListener('pointerup', () => {
  if (dragId === null) return;
  if (!dragMoved) {
    const loc = state.locations.find((l) => l.id === dragId);
    if (loc) {
      selectedId = loc.id;
      $('#locId').value = loc.id;
      $('#locName').value = loc.name;
      drawMap();
    }
  }
  dragId = null;
});

log('Program siap digunakan.');
loadState();
