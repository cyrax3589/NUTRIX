<table border="0" cellspacing="0" cellpadding="0">
  <tr>
    <td width="115" valign="middle" align="center">
      <img src="https://github.com/user-attachments/assets/c7786d29-6fbc-4a02-8c47-0f988d6f349b" alt="NUTRIX Logo" width="100" />
    </td>
    <td valign="middle">
      <img src="https://github.com/user-attachments/assets/0e8f3560-c27e-46b2-b032-f37dfd6fa62f" alt="NUTRIX" height="48" />
      <p><strong>Nutrient Monitoring &amp; Intelligence Exchange System for AIoT-Based Soil Analysis</strong></p>
      <p>
        <img src="https://img.shields.io/badge/Edge-ESP32%20%7C%20C%2B%2B-0277BD?style=flat-square" alt="Edge" />
        <img src="https://img.shields.io/badge/Backend-FastAPI%20%7C%20Python-00695C?style=flat-square" alt="Backend" />
        <img src="https://img.shields.io/badge/Database-MongoDB%20Atlas-2E7D32?style=flat-square" alt="Database" />
        <img src="https://img.shields.io/badge/Mobile-Android%20%7C%20Kotlin-388E3C?style=flat-square" alt="Mobile" />
        <img src="https://img.shields.io/badge/Security-TLS%20%7C%20Root%20CA-455A64?style=flat-square" alt="Security" />
      </p>
    </td>
  </tr>
</table>

<hr />

<p>
  <strong>NUTRIX</strong> (<em>Nutrient Monitoring &amp; Intelligence Exchange System</em>) transforms raw field telemetry into actionable agronomic intelligence. Built across embedded edge hardware, a cloud-native FastAPI pipeline, MongoDB Atlas, and a native Android application, the platform delivers continuous soil health tracking alongside AI-driven crop, fertilizer, and irrigation recommendations.
</p>

<p align="center">
  <img src="https://github.com/user-attachments/assets/163fc1b1-cf98-4a3e-a2ea-adeee3c899de" alt="NUTRIX Platform Overview" width="100%" />
</p>

<hr />

<h2>Key Capabilities</h2>

<table>
  <tr>
    <td width="50%" valign="top">
      <h3>Real-Time Edge Telemetry</h3>
      <ul>
        <li>12-bit multi-sample ADC filtering (20 samples @ 50 ms intervals) for noise-free soil moisture acquisition.</li>
        <li>I2C environmental sensing via BMP280 with automated hardware fault recovery and fallback addressing.</li>
        <li>Modular hardware bus engineered for seamless soil pH and NPK macronutrient sensor integration.</li>
      </ul>
    </td>
    <td width="50%" valign="top">
      <h3>Zero-Trust Cloud Ingestion</h3>
      <ul>
        <li>Certificate-pinned HTTPS/TLS transmission from ESP32 to Render using root CA verification.</li>
        <li>NTP clock synchronization (UTC+05:30) gating telemetry uploads until valid timestamps are locked.</li>
        <li>Strict Pydantic payload validation and asynchronous persistence on MongoDB Atlas.</li>
      </ul>
    </td>
  </tr>
  <tr>
    <td width="50%" valign="top">
      <h3>AI Agronomic Decision Engine</h3>
      <ul>
        <li>Automated threshold classification profiling soil parameters against crop-specific reference ranges.</li>
        <li>Machine learning crop suitability ranking tailored to real-time microclimate and soil conditions.</li>
        <li>Targeted NPK deficiency detection and precision fertilizer/irrigation advisory.</li>
      </ul>
    </td>
    <td width="50%" valign="top">
      <h3>Native Android Experience</h3>
      <ul>
        <li>Live field telemetry dashboard backed by REST API polling and BLE diagnostic probe support.</li>
        <li>Historical parameter trend visualization, soil test logging, and exportable field reports.</li>
        <li>Built-in fertilizer calculators, weather advisories, and multi-language localization.</li>
      </ul>
    </td>
  </tr>
</table>

<hr />

<h2>System Architecture</h2>

<p align="center">
  <img src="https://github.com/user-attachments/assets/adc21ca3-a35a-4f86-b11a-c1ef77809059" alt="NUTRIX System Architecture" width="90%" />
</p>

<hr />

<h2>Hardware Pinout &amp; Calibration</h2>

<table>
  <thead>
    <tr>
      <th align="left">Module</th>
      <th align="left">Bus / Pin</th>
      <th align="left">Specification &amp; Calibration</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td><strong>Soil Moisture Sensor</strong></td>
      <td><code>GPIO 34</code> (ADC1)</td>
      <td>12-bit resolution (0–4095) | Dry Ref: <code>2835</code> | Wet Ref: <code>1325</code> | Clamped <code>0–100%</code></td>
    </tr>
    <tr>
      <td><strong>BMP280 Sensor</strong></td>
      <td><code>GPIO 32</code> (SDA), <code>GPIO 33</code> (SCL)</td>
      <td>I2C (<code>0x76</code> / <code>0x77</code>) | Temp: <code>-40°C to 85°C</code> | Pressure: <code>300–1100 hPa</code></td>
    </tr>
    <tr>
      <td><strong>pH &amp; NPK Expansion</strong></td>
      <td>ADC / UART Interface</td>
      <td>Modular slots mapped to <code>ph_value</code>, <code>nitrogen_mg_kg</code>, <code>phosphorus_mg_kg</code>, <code>potassium_mg_kg</code></td>
    </tr>
  </tbody>
</table>

<hr />

<h2>API Reference</h2>

<table>
  <thead>
    <tr>
      <th align="left">Method</th>
      <th align="left">Endpoint</th>
      <th align="left">Description</th>
      <th align="left">Response</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td><code>GET</code></td>
      <td><code>/</code></td>
      <td>Service liveness check</td>
      <td><code>200 OK</code></td>
    </tr>
    <tr>
      <td><code>GET</code></td>
      <td><code>/health</code></td>
      <td>API status and live MongoDB Atlas ping verification</td>
      <td><code>{"api": "ok", "database": "connected"}</code></td>
    </tr>
    <tr>
      <td><code>POST</code></td>
      <td><code>/api/v1/readings</code></td>
      <td>Ingest validated sensor telemetry payload</td>
      <td><code>201 Created</code></td>
    </tr>
    <tr>
      <td><code>GET</code></td>
      <td><code>/api/v1/readings/latest</code></td>
      <td>Fetch most recent telemetry document</td>
      <td><code>200 OK</code> (JSON Document)</td>
    </tr>
  </tbody>
</table>

<details>
  <summary><strong>View Sample Telemetry JSON Payload</strong></summary>
  <br />
<pre><code class="language-json">{
  "device_id": "NUTRIX_001",
  "sensor": "nutrix_multiparameter",
  "raw": 2370,
  "unit": "adc",
  "moisture_percent": 30.8,
  "ph_value": 3.42,
  "temperature_c": 30.05,
  "pressure_hpa": 922.11,
  "nitrogen_mg_kg": 0,
  "phosphorus_mg_kg": 0,
  "potassium_mg_kg": 0,
  "timestamp": "2026-11-05T08:50:20.000Z"
}</code></pre>
</details>

<hr />

<h2>Product Gallery</h2>

<details open>
  <summary><strong>Mobile Application UI</strong></summary>
  <br />
  <table>
    <tr>
      <td align="center" width="33%">
        <img src="assets/screenshots/app_dashboard.png" alt="Live Dashboard" width="100%" />
        <br />
        <sub><strong>Live Telemetry Dashboard</strong></sub>
      </td>
      <td align="center" width="33%">
        <img src="assets/screenshots/app_recommendations.png" alt="AI Recommendations" width="100%" />
        <br />
        <sub><strong>Crop &amp; Fertilizer Advisory</strong></sub>
      </td>
      <td align="center" width="33%">
        <img src="assets/screenshots/app_history.png" alt="Analytics & History" width="100%" />
        <br />
        <sub><strong>Historical Trends &amp; Reports</strong></sub>
      </td>
    </tr>
  </table>
</details>

<details open>
  <summary><strong>Hardware &amp; Cloud Telemetry</strong></summary>
  <br />
  <table>
    <tr>
      <td align="center" width="50%">
        <img src="assets/screenshots/hardware_setup.png" alt="ESP32 Hardware Node" width="100%" />
        <br />
        <sub><strong>ESP32 Sensing Node</strong></sub>
      </td>
      <td align="center" width="50%">
        <img src="assets/screenshots/serial_monitor.png" alt="Telemetry Logs" width="100%" />
        <br />
        <sub><strong>Live HTTPS Telemetry &amp; Atlas Persistence</strong></sub>
      </td>
    </tr>
  </table>
</details>

<hr />

<h2>Quick Start</h2>

<h3>Backend Service</h3>
<pre><code class="language-bash">git clone https://github.com/YOUR_GITHUB_USERNAME/NUTRIX.git
cd NUTRIX/backend
pip install -r requirements.txt
export MONGODB_URI="mongodb+srv://&lt;user&gt;:&lt;password&gt;@&lt;cluster&gt;.mongodb.net/NUTRIX"
uvicorn main:app --host 0.0.0.0 --port 8000</code></pre>

<h3>Edge Firmware</h3>
<ol>
  <li>Open the ESP32 sketch in <strong>Arduino IDE</strong> with <code>Adafruit_BMP280</code> installed.</li>
  <li>Update Wi-Fi credentials, target HTTPS endpoint, and root CA certificate.</li>
  <li>Flash to ESP32 (<code>115200</code> baud) with Soil Moisture on <code>GPIO 34</code> and BMP280 on <code>GPIO 32/33</code>.</li>
</ol>

<h3>Android Client</h3>
<ol>
  <li>Open <code>android/</code> in <strong>Android Studio</strong>.</li>
  <li>Point the API base URL to your FastAPI deployment and build the APK.</li>
</ol>

<hr />

<h2>Collaborators</h2>

<table>
  <thead>
    <tr>
      <th align="left">Collaborator</th>
      <th align="center">Connect</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td><strong>Debabrata Kuiry</strong></td>
      <td align="center">
        <a href="https://github.com/YOUR_GITHUB_USERNAME" target="_blank">
          <img src="assets/icons/github.png" alt="GitHub" width="22" height="22" />
        </a>
        &nbsp;&nbsp;
        <a href="https://linkedin.com/in/YOUR_LINKEDIN_USERNAME" target="_blank">
          <img src="assets/icons/linkedin.png" alt="LinkedIn" width="22" height="22" />
        </a>
      </td>
    </tr>
    <tr>
      <td><strong>Anagha P Kulkarni</strong></td>
      <td align="center">
        <a href="https://github.com/YOUR_GITHUB_USERNAME" target="_blank">
          <img src="assets/icons/github.png" alt="GitHub" width="22" height="22" />
        </a>
        &nbsp;&nbsp;
        <a href="https://linkedin.com/in/YOUR_LINKEDIN_USERNAME" target="_blank">
          <img src="assets/icons/linkedin.png" alt="LinkedIn" width="22" height="22" />
        </a>
      </td>
    </tr>
    <tr>
      <td><strong>B Chiru Vaibhav</strong></td>
      <td align="center">
        <a href="https://github.com/YOUR_GITHUB_USERNAME" target="_blank">
          <img src="assets/icons/github.png" alt="GitHub" width="22" height="22" />
        </a>
        &nbsp;&nbsp;
        <a href="https://linkedin.com/in/YOUR_LINKEDIN_USERNAME" target="_blank">
          <img src="assets/icons/linkedin.png" alt="LinkedIn" width="22" height="22" />
        </a>
      </td>
    </tr>
  </tbody>
</table>
