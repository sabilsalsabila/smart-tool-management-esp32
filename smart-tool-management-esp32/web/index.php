<!DOCTYPE html>
<html lang="id">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>SMART TOOLS MANAGEMENT</title>
<style>
  body { margin: 0; padding: 32px 12px; background: #f0f2f5; font-family: Arial, Helvetica, sans-serif; color: #111; }
  .card { max-width: 420px; margin: 0 auto 20px; background: #fff; border-radius: 12px;
          padding: 20px 24px; box-shadow: 0 2px 8px rgba(0,0,0,.12); }
  h1 { margin: 0 0 16px; text-align: center; font-size: 22px; color: #1565c0; }
  h2 { margin: 0 0 12px; text-align: center; font-size: 16px; color: #1565c0; }
  .row { display: flex; padding: 5px 0; font-size: 14px; }
  .row .k { width: 90px; color: #333; }
  .row .v { font-weight: bold; }
  table { width: 100%; border-collapse: collapse; font-size: 12px; text-align: center; }
  th { background: #0b5ed7; color: #fff; padding: 6px; }
  td { padding: 6px; border-bottom: 1px solid #e5e7eb; }
  .ok { color: #1b7f1b; font-weight: bold; }
</style>
</head>
<body>
  <div class="card">
    <h1>SMART TOOLS MANAGEMENT</h1>
    <div class="row"><div class="k">Status</div><div class="v" id="status">-</div></div>
    <div class="row"><div class="k">User</div><div class="v" id="user">-</div></div>
    <div class="row"><div class="k">UID</div><div class="v" id="uid">-</div></div>
    <div class="row"><div class="k">Servo</div><div class="v" id="servo">-</div></div>
  </div>

  <div class="card">
    <h2>RIWAYAT AKSES TERAKHIR</h2>
    <table>
      <thead><tr><th>Waktu</th><th>Nama</th><th>UID</th><th>Status</th></tr></thead>
      <tbody id="logs"></tbody>
    </table>
  </div>

<script>
// Refreshes the data every 2 seconds without reloading the page.
async function refresh() {
  try {
    const res = await fetch('data.php', { cache: 'no-store' });
    const d = await res.json();
    document.getElementById('status').textContent = d.state.status;
    document.getElementById('user').textContent   = d.state.user_name;
    document.getElementById('uid').textContent    = d.state.uid;
    document.getElementById('servo').textContent  = d.state.servo;

    const body = document.getElementById('logs');
    body.textContent = '';
    d.logs.forEach(r => {
      const tr = document.createElement('tr');
      [r.waktu, r.nama, r.uid, r.status].forEach((val, i) => {
        const td = document.createElement('td');
        td.textContent = val;
        if (i === 3) td.className = 'ok';
        tr.appendChild(td);
      });
      body.appendChild(tr);
    });
  } catch (e) { /* keep the last data on screen if the request fails */ }
}
refresh();
setInterval(refresh, 2000);
</script>
</body>
</html>
