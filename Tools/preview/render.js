// Rend les aperçus hors moteur des niveaux (Chromium headless + three.js).
//   node Tools/preview/render.js [dossier_sortie]
// Nécessite : npm install (dans Tools/preview) et Playwright disponible.
const http = require('http');
const fs = require('fs');
const path = require('path');
const { chromium } = require('playwright');

const ROOT = path.resolve(__dirname, '..', '..');
const OUT = path.resolve(process.argv[2] || path.join(__dirname, 'out'));
fs.mkdirSync(OUT, { recursive: true });

const types = { '.html': 'text/html', '.js': 'text/javascript', '.json': 'application/json', '.png': 'image/png', '.glb': 'model/gltf-binary' };
const server = http.createServer((req, res) => {
  const p = path.join(ROOT, decodeURIComponent(req.url.split('?')[0]));
  if (!p.startsWith(ROOT) || !fs.existsSync(p)) { res.writeHead(404); return res.end(); }
  res.writeHead(200, { 'Content-Type': types[path.extname(p)] || 'application/octet-stream' });
  fs.createReadStream(p).pipe(res);
});

server.listen(0, async () => {
  const port = server.address().port;
  const browser = await chromium.launch({ args: ['--use-gl=angle', '--use-angle=swiftshader', '--enable-unsafe-swiftshader'] });
  try {
    for (const map of ['L_Exploration', 'L_Battle']) {
      const page = await browser.newPage({ viewport: { width: 1600, height: 900 } });
      page.on('console', m => { if (m.type() === 'error') console.error(`[${map}]`, m.text()); });
      page.on('pageerror', e => console.error(`[${map}]`, e.message));
      await page.goto(`http://127.0.0.1:${port}/Tools/preview/preview.html?map=${map}`);
      await page.waitForFunction('window.__done === true', null, { timeout: 120000 });
      await page.screenshot({ path: path.join(OUT, `${map}_preview.png`) });
      console.log('ok', map);
      await page.close();
    }
  } finally {
    await browser.close();
    server.close();
  }
});
