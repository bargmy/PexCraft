// Exercise the same offline file that the workflow distributes.
const { chromium } = require('playwright-core');
const { pathToFileURL } = require('node:url');
const { PNG } = require('pngjs');

async function test() {
  const browser = await chromium.launch({
    executablePath: process.env.CHROME_BIN || '/usr/bin/google-chrome',
    args: ['--enable-unsafe-swiftshader']
  });
  try {
    const page = await browser.newPage({ viewport: { width: 800, height: 450 } });
    const errors = [];
    page.on('pageerror', error => errors.push(error));
    await page.goto(pathToFileURL(process.argv[2]).href);
    if (await page.title() !== 'PexCraft') throw Error('Unexpected game title');
    for (let attempt = 0; attempt < 20; attempt++) {
      await page.waitForTimeout(500);
      if (errors.length) throw errors[0];
      const shot = await page.screenshot();
      const { data } = PNG.sync.read(shot);
      let lit = 0;
      for (let i = 0; i < data.length; i += 4) {
        if (data[i] + data[i+1] + data[i+2] > 90) lit++;
      }
      if (lit > data.length / 40) {
        if (process.env.PEX_SCREENSHOT) require('node:fs').writeFileSync(process.env.PEX_SCREENSHOT, shot);
        console.log('Offline WASM rendered a visible frame');
        return;
      }
    }
    throw Error('Offline WASM remained blank');
  } finally {
    await browser.close();
  }
}
test().catch(error => { console.error(error); process.exitCode = 1; });
