const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html>
<head>
  <meta charset="UTF-8">
  <title>Soil Monitor</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <script src="https://cdn.jsdelivr.net/npm/chart.js"></script>
  <style>
    body { font-family: 'Segoe UI', sans-serif; background-color: #121212; color: #e0e0e0; margin: 0; padding: 20px; text-align: center; }
    h1 { color: #bb86fc; }
    .container { max-width: 800px; margin: 0 auto; }
    
    /* Cards */
    .card { background-color: #1e1e1e; border-radius: 12px; padding: 20px; margin-bottom: 20px; box-shadow: 0 4px 6px rgba(0,0,0,0.3); }
    .card h3 { color: #a0a0a0; margin-top: 0; }
    
    /* Sensor Grid */
    .grid { display: grid; grid-template-columns: repeat(auto-fit, minmax(150px, 1fr)); gap: 15px; }
    .val-box { background: #2c2c2c; padding: 15px; border-radius: 8px; }
    .value { font-size: 2rem; font-weight: bold; color: #03dac6; }
    .unit { font-size: 0.9rem; color: #888; }
    .val-box.soil .value { color: #cf6679; } /* Red/Pink for soil */
    
    /* Inputs */
    input { background: #333; border: 1px solid #555; color: white; padding: 8px; border-radius: 4px; width: 80px; text-align: center; }
    button { background-color: #03dac6; color: black; border: none; padding: 10px 20px; border-radius: 4px; cursor: pointer; font-weight: bold; margin-top: 10px; }
    button:hover { background-color: #018786; }
    
    /* Chart */
    canvas { max-width: 100%; height: 300px; }
  </style>
</head>
<body>
  <div class="container">
    <h1>🌱 Soil & Enviro Monitor</h1>

    <!-- Sensor Values -->
    <div class="card">
      <div class="grid">
        <div class="val-box soil">
          <h3>Moisture</h3>
          <div><span id="soil">--</span> <span class="unit">%</span></div>
        </div>
        <div class="val-box">
          <h3>Temp</h3>
          <div><span id="temp">--</span> <span class="unit">&deg;C</span></div>
        </div>
        <div class="val-box">
          <h3>Humidity</h3>
          <div><span id="hum">--</span> <span class="unit">%</span></div>
        </div>
      </div>
    </div>

    <!-- Chart -->
    <div class="card">
      <h3>Live History</h3>
      <canvas id="sensorChart"></canvas>
    </div>

    <!-- Calibration -->
    <div class="card">
      <h3>Calibration Settings</h3>
      <p style="font-size: 0.8rem; color: #888;">Current Raw Value: <span id="raw">--</span></p>
      <form onsubmit="saveCal(event)">
        <label>Dry (Air): </label> <input type="number" id="dryVal">
        <label>Wet (Water): </label> <input type="number" id="wetVal">
        <br>
        <button type="submit">Save Calibration</button>
      </form>
    </div>
  </div>

<script>
  // Chart Setup
  const ctx = document.getElementById('sensorChart').getContext('2d');
  const chart = new Chart(ctx, {
    type: 'line',
    data: {
      labels: [],
      datasets: [
        { label: 'Soil %', borderColor: '#cf6679', data: [] },
        { label: 'Temp C', borderColor: '#03dac6', data: [] },
        { label: 'Humidity %', borderColor: '#42a5f5', data: [] }
      ]
    },
    options: {
      responsive: true,
      scales: { x: { display: false }, y: { beginAtZero: true } }
    }
  });

  function addData(soil, temp, hum) {
    const now = new Date().toLocaleTimeString();
    if (chart.data.labels.length > 20) {
      chart.data.labels.shift();
      chart.data.datasets[0].data.shift();
      chart.data.datasets[1].data.shift();
      chart.data.datasets[2].data.shift();
    }
    chart.data.labels.push(now);
    chart.data.datasets[0].data.push(soil);
    chart.data.datasets[1].data.push(temp);
    chart.data.datasets[2].data.push(hum);
    chart.update();
  }

  function fetchData() {
    fetch('/api/data')
      .then(r => r.json())
      .then(data => {
        document.getElementById('soil').innerText = data.soil;
        document.getElementById('temp').innerText = data.temp;
        document.getElementById('hum').innerText = data.hum;
        document.getElementById('raw').innerText = data.raw; 
        addData(data.soil, data.temp, data.hum);
      });
  }

  function fetchCal() {
    fetch('/api/cal')
      .then(r => r.json())
      .then(data => {
        document.getElementById('dryVal').value = data.dry;
        document.getElementById('wetVal').value = data.wet;
      });
  }

  function saveCal(e) {
    e.preventDefault();
    const dry = document.getElementById('dryVal').value;
    const wet = document.getElementById('wetVal').value;
    fetch(`/api/setcal?dry=${dry}&wet=${wet}`, { method: 'POST' })
      .then(r => alert('Calibration Saved!'));
  }

  setInterval(fetchData, 2000);
  window.onload = () => { fetchData(); fetchCal(); };
</script>
</body>
</html>
)rawliteral";