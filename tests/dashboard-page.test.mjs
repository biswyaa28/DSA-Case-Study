import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import vm from 'node:vm';

function loadDashboardSandbox() {
  const html = fs.readFileSync(new URL('../index.html', import.meta.url), 'utf8');
  const script = html.match(/<script>([\s\S]*)<\/script>/)?.[1];

  const tabBarNode = { innerHTML: '', appendChild() {} };
  const mainContentNode = { innerHTML: '', appendChild() {} };

  const sandbox = {
    console,
    setInterval: () => 0,
    clearInterval: () => {},
    setTimeout: () => 0,
    clearTimeout: () => {},
    Date,
    Math,
    document: {
      getElementById(id) {
        if (id === 'tabBar') return tabBarNode;
        if (id === 'mainContent') return mainContentNode;
        return { innerHTML: '', appendChild() {}, getContext() { return {}; } };
      },
      querySelectorAll() { return []; },
      createElement() {
        return {
          className: '',
          textContent: '',
          dataset: {},
          style: {},
          addEventListener() {},
          appendChild() {},
          getContext() { return {}; },
        };
      },
    },
    window: {},
  };

  vm.createContext(sandbox);
  vm.runInContext(`${script}\nthis.__dashboard = {
    TABS,
    SAMPLE_REGIONS,
    INVENTORY_ITEMS,
    SAMPLE_REQUESTS,
    getOverviewMetrics: typeof getOverviewMetrics === 'function' ? getOverviewMetrics : undefined,
    MORE_INFO_CONTENT: typeof MORE_INFO_CONTENT !== 'undefined' ? MORE_INFO_CONTENT : undefined,
    renderMoreInfoCard: typeof renderMoreInfoCard === 'function' ? renderMoreInfoCard : undefined,
    renderDemoLayout: typeof renderDemoLayout === 'function' ? renderDemoLayout : undefined,
    getInventoryStatusMarkup: typeof getInventoryStatusMarkup === 'function' ? getInventoryStatusMarkup : undefined,
    getRouteStatusMarkup: typeof getRouteStatusMarkup === 'function' ? getRouteStatusMarkup : undefined,
    getAccessStatusMarkup: typeof getAccessStatusMarkup === 'function' ? getAccessStatusMarkup : undefined,
  };`, sandbox);
  return sandbox.__dashboard;
}

test('overview opens first and preserves the five algorithm demos', () => {
  const dashboard = loadDashboardSandbox();
  assert.deepEqual(
    JSON.parse(JSON.stringify(dashboard.TABS.map((tab) => tab.id))),
    ['overview', 'queue', 'severity', 'inventory', 'route', 'access'],
  );
});

test('overview metrics summarize the current sample data', () => {
  const dashboard = loadDashboardSandbox();
  assert.equal(typeof dashboard.getOverviewMetrics, 'function');
  assert.deepEqual(JSON.parse(JSON.stringify(dashboard.getOverviewMetrics())), [
    { label: 'Critical Regions', value: '4', tone: 'alert' },
    { label: 'Supply Items', value: '15', tone: 'accent' },
    { label: 'Open Requests', value: '5', tone: 'success' },
    { label: 'Warehouses', value: '3', tone: 'info' },
  ]);
});

test('more info metadata exists for every demo tab', () => {
  const dashboard = loadDashboardSandbox();
  assert.deepEqual(JSON.parse(JSON.stringify(Object.keys(dashboard.MORE_INFO_CONTENT))), [
    'queue',
    'severity',
    'inventory',
    'route',
    'access',
  ]);
  assert.equal(dashboard.MORE_INFO_CONTENT.queue.kicker, 'FIFO');
});

test('overview render includes the presentation hero and metrics grid', () => {
  const html = fs.readFileSync(new URL('../index.html', import.meta.url), 'utf8');
  assert.match(html, /function renderOverview\(\)/);
  assert.match(html, /class="hero-panel/);
  assert.match(html, /class="hero-grid"/);
  assert.match(html, /class="metric-grid"/);
  assert.match(html, /class="algorithm-pill-list"/);
});

test('shared demo layout renders a More Info panel for queue and severity', () => {
  const dashboard = loadDashboardSandbox();
  assert.equal(typeof dashboard.renderMoreInfoCard, 'function');
  assert.equal(typeof dashboard.renderDemoLayout, 'function');

  const queueInfo = dashboard.renderMoreInfoCard('queue');
  assert.match(queueInfo, /More Info/);
  assert.match(queueInfo, /FIFO/);

  const layout = dashboard.renderDemoLayout({
    title: 'Request Queue',
    description: 'FIFO demo',
    controlsHtml: '<button>Run</button>',
    visualHtml: '<div>visual</div>',
    statusHtml: '<div>status</div>',
    infoKey: 'queue',
  });

  assert.match(layout, /class="demo-layout"/);
  assert.match(layout, /class="demo-main/);
  assert.match(layout, /class="more-info-card/);
});

test('inventory, route, and accessibility tabs use the shared demo layout', () => {
  const dashboard = loadDashboardSandbox();

  const inventoryHtml = dashboard.renderDemoLayout({
    title: 'Inventory Management',
    description: 'Binary search demo',
    controlsHtml: '',
    visualHtml: '',
    statusHtml: '',
    infoKey: 'inventory',
  });
  assert.match(inventoryHtml, /class="demo-layout/);

  const routeHtml = dashboard.renderDemoLayout({
    title: 'Route Optimization',
    description: 'Dijkstra demo',
    controlsHtml: '',
    visualHtml: '',
    statusHtml: '',
    infoKey: 'route',
  });
  assert.match(routeHtml, /class="demo-layout/);

  const accessHtml = dashboard.renderDemoLayout({
    title: 'Accessibility',
    description: 'BFS demo',
    controlsHtml: '',
    visualHtml: '',
    statusHtml: '',
    infoKey: 'access',
  });
  assert.match(accessHtml, /class="demo-layout/);

  const infoKeys = ['queue', 'severity', 'inventory', 'route', 'access'];
  infoKeys.forEach(key => {
    const info = dashboard.MORE_INFO_CONTENT[key];
    assert.ok(info, `MORE_INFO_CONTENT missing key: ${key}`);
    assert.ok(info.kicker, `kicker missing for ${key}`);
    assert.ok(info.title, `title missing for ${key}`);
    assert.ok(info.body, `body missing for ${key}`);
    assert.ok(info.factLabel, `factLabel missing for ${key}`);
    assert.ok(info.factValue, `factValue missing for ${key}`);
    assert.ok(info.takeaway, `takeaway missing for ${key}`);
  });
});
