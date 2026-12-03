<table border="0" cellspacing="0" cellpadding="0">
  <tr>
    <td width="110" valign="middle" align="center">
      <img src="assets/nutrix_logo.png" alt="NUTRIX Logo" width="95" />
    </td>
    <td valign="middle">
      <h1>NUTRIX</h1>
      <p><strong>Nutrient Monitoring &amp; Intelligence Exchange System for AIoT-Based Soil Analysis</strong></p>
      <p>
        <img src="https://img.shields.io/badge/Architecture-AIoT%20%7C%20Cloud%20%7C%20Mobile-2E7D32?style=flat-square" alt="Architecture" />
        <img src="https://img.shields.io/badge/Hardware-ESP32%20%7C%20BMP280%20%7C%20Soil%20Sensors-0277BD?style=flat-square" alt="Hardware" />
        <img src="https://img.shields.io/badge/Backend-Python%20%7C%20FastAPI%20%7C%20MongoDB%20Atlas-00695C?style=flat-square" alt="Backend" />
        <img src="https://img.shields.io/badge/Mobile-Android%20%7C%20Kotlin-388E3C?style=flat-square" alt="Mobile" />
        <img src="https://img.shields.io/badge/Deployment-Render%20HTTPS-455A64?style=flat-square" alt="Deployment" />
      </p>
    </td>
  </tr>
</table>

<hr />

<h2>Collaborators &amp; Team</h2>

<table>
  <thead>
    <tr>
      <th align="left">Team Member</th>
      <th align="left">USN</th>
      <th align="left">Role &amp; Institution</th>
      <th align="center">Profiles</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td><strong>Debabrata Kuiry</strong></td>
      <td><code>1AH23CS032</code></td>
      <td>B.E. Computer Science &amp; Engineering, Dr. ACSCE</td>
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
      <td><code>1AH23CS012</code></td>
      <td>B.E. Computer Science &amp; Engineering, Dr. ACSCE</td>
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
      <td><code>1AH23CS021</code></td>
      <td>B.E. Computer Science &amp; Engineering, Dr. ACSCE</td>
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

<p>
  <strong>Project Supervisor:</strong> Dr. Nandha Gopal S M (Professor, Dept. of CSE, Dr. ACS College of Engineering, Bengaluru)<br />
  <strong>Project Coordinator:</strong> Ms. Vishaka Rani (Assistant Professor, Dept. of CSE, Dr. ACS College of Engineering, Bengaluru)<br />
  <strong>Affiliation:</strong> Department of Computer Science and Engineering, Dr. ACS College of Engineering (Affiliated to Visvesvaraya Technological University, Belagavi) | Academic Year 2026–2027
</p>

<hr />

<h2>Table of Contents</h2>

<ul>
  <li><a href="#overview">1. Overview</a></li>
  <li><a href="#system-architecture">2. System Architecture</a></li>
  <li><a href="#hardware-configuration--wiring">3. Hardware Configuration &amp; Wiring</a></li>
  <li><a href="#calibration--signal-processing">4. Calibration &amp; Signal Processing</a></li>
  <li><a href="#cloud-backend--api-specification">5. Cloud Backend &amp; API Specification</a></li>
  <li><a href="#database-schema-mongodb-atlas">6. Database Schema (MongoDB Atlas)</a></li>
  <li><a href="#ai-recommendation-engine">7. AI Recommendation Engine</a></li>
  <li><a href="#android-mobile-application">8. Android Mobile Application</a></li>
  <li><a href="#visual-documentation--screenshots">9. Visual Documentation &amp; Screenshots</a></li>
  <li><a href="#verification--testing-matrix">10. Verification &amp; Testing Matrix</a></li>
  <li><a href="#installation--deployment">11. Installation &amp; Deployment</a></li>
</ul>

<hr />

<h2 id="overview">1. Overview</h2>

<p>
  <strong>NUTRIX (Nutrient Monitoring &amp; Intelligence Exchange System for AIoT-Based Soil Analysis)</strong> is an end-to-end Artificial Intelligence of Things (AIoT) precision agriculture platform designed to replace slow, periodic laboratory soil inspections with continuous, cloud-connected field monitoring and intelligent decision support.
</p>

<p>
  The platform bridges embedded hardware sensing, secure cloud infrastructure, machine learning inference, and mobile visualization:
</p>

<ul>
  <li><strong>Real-Time Edge Acquisition:</strong> An ESP32 microcontroller interfaces with soil moisture and BMP280 environmental sensors (with modular architectural support for soil pH and NPK macronutrient sensors) to capture field metrics at 10-second intervals.</li>
  <li><strong>Certificate-Verified Cloud Telemetry:</strong> Sensor readings are synchronized via Network Time Protocol (NTP, UTC+05:30), structured into JSON payloads, and transmitted over TLS/HTTPS using trusted root CA verification to a FastAPI server hosted on Render.</li>
  <li><strong>Centralized NoSQL Persistence:</strong> Validated telemetry records are persisted in MongoDB Atlas under the <code>NUTRIX</code> cluster for historical trend tracking and downstream analytical inference.</li>
  <li><strong>AI Decision Support &amp; Mobile Delivery:</strong> A Python analytical engine evaluates soil condition profiles against agronomic reference thresholds to generate crop suitability, fertilizer, and irrigation recommendations delivered through a native Kotlin Android application.</li>
</ul>

<hr />

<h2 id="system-architecture">2. System Architecture</h2>

<p>
  NUTRIX is structured into five decoupled operational layers that isolate hardware acquisition from cloud persistence, analytical modeling, and client presentation.
</p>

<div align="center">
  <img src="assets/diagrams/system_architecture.png" alt="NUTRIX 5-Layer System Architecture Diagram" width="85%" />
  <br />
  <em>Figure 1: End-to-End 5-Layer AIoT System Architecture</em>
</div>

<br />

<table>
  <thead>
    <tr>
      <th align="left">Architectural Layer</th>
      <th align="left">Core Technologies</th>
      <th align="left">Responsibilities</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td><strong>1. Sensing Layer</strong></td>
      <td>ESP32, Capacitive/Analog Soil Moisture Sensor, BMP280, Soil pH &amp; NPK Modules</td>
      <td>Multi-sample ADC conversion, I2C environmental polling, hardware fault recovery, and raw unit conversion.</td>
    </tr>
    <tr>
      <td><strong>2. Communication Layer</strong></td>
      <td>IEEE 802.11 Wi-Fi, HTTPS/TLS (Root CA), NTP, JSON</td>
      <td>Automated Wi-Fi reconnection, IST timestamping, and encrypted HTTP POST telemetry transmission.</td>
    </tr>
    <tr>
      <td><strong>3. Backend Processing Layer</strong></td>
      <td>Python, FastAPI, Uvicorn, Pydantic</td>
      <td>Schema enforcement, range boundary validation, API routing, and service health monitoring on Render.</td>
    </tr>
    <tr>
      <td><strong>4. Database &amp; AI Layer</strong></td>
      <td>MongoDB Atlas, Python AI/ML Engine</td>
      <td>Document persistence across <code>Readings</code>, <code>Devices</code>, and <code>Recomendations</code> collections; threshold classification and crop/fertilizer inference.</td>
    </tr>
    <tr>
      <td><strong>5. User Interface Layer</strong></td>
      <td>Android SDK, Kotlin, Android Studio</td>
      <td>Live telemetry dashboard, historical trend charts, BLE probe diagnostics, crop/fertilizer advisory, and report export.</td>
    </tr>
  </tbody>
</table>

<p><strong>Primary Telemetry Pipeline:</strong></p>
<pre><code>Soil &amp; Environmental Sensors ──► ESP32 (ADC / I2C) ──► Wi-Fi + TLS/HTTPS (JSON) ──► Render FastAPI ──► MongoDB Atlas ──► Android App</code></pre>

<hr />

<h2 id="hardware-configuration--wiring">3. Hardware Configuration &amp; Wiring</h2>

<h3>Hardware Bill of Materials</h3>

<table>
  <thead>
    <tr>
      <th align="left">Component</th>
      <th align="left">Interface / Protocol</th>
      <th align="left">Operational Role</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td><strong>ESP32 Microcontroller</strong></td>
      <td>12-bit ADC, I2C, Wi-Fi</td>
      <td>Central acquisition controller, firmware execution, NTP sync, and HTTPS client.</td>
    </tr>
    <tr>
      <td><strong>Soil Moisture Sensor</strong></td>
      <td>Analog (GPIO 34)</td>
      <td>Measures volumetric soil water content via 20-sample averaged ADC conversion.</td>
    </tr>
    <tr>
      <td><strong>BMP280 Environmental Sensor</strong></td>
      <td>I2C (0x76 / 0x77 fallback)</td>
      <td>Measures ambient temperature (°C) and barometric pressure (hPa).</td>
    </tr>
    <tr>
      <td><strong>Soil pH Sensor</strong></td>
      <td>Analog / Signal Conditioning</td>
      <td>Measures soil acidity/alkalinity for crop suitability profiling (modular expansion).</td>
    </tr>
    <tr>
      <td><strong>NPK Nutrient Sensor</strong></td>
      <td>Digital / Serial Interface</td>
      <td>Estimates Nitrogen (N), Phosphorus (P), and Potassium (K) concentrations (modular expansion).</td>
    </tr>
    <tr>
      <td><strong>Regulated Power Supply</strong></td>
      <td>3.3V / 5V DC</td>
      <td>Provides stable voltage regulation for continuous field sensor operation and Wi-Fi bursts.</td>
    </tr>
  </tbody>
</table>

<h3>ESP32 Pinout Mapping</h3>

<table>
  <thead>
    <tr>
      <th align="left">Sensor / Peripheral</th>
      <th align="left">Signal Pin</th>
      <th align="left">ESP32 Pin</th>
      <th align="left">Configuration Notes</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td>Soil Moisture Sensor</td>
      <td><code>AOUT</code></td>
      <td><code>GPIO 34</code></td>
      <td>12-bit ADC resolution (0–4095 nominal range)</td>
    </tr>
    <tr>
      <td>BMP280 Sensor</td>
      <td><code>SDA</code></td>
      <td><code>GPIO 32</code></td>
      <td>I2C Data Line (Primary address <code>0x76</code>, fallback <code>0x77</code>)</td>
    </tr>
    <tr>
      <td>BMP280 Sensor</td>
      <td><code>SCL</code></td>
      <td><code>GPIO 33</code></td>
      <td>I2C Clock Line</td>
    </tr>
  </tbody>
</table>

<h3>Firmware Libraries &amp; Operational Timers</h3>

<ul>
  <li><strong>Core Libraries:</strong> <code>WiFi.h</code>, <code>WiFiClientSecure.h</code>, <code>HTTPClient.h</code>, <code>Wire.h</code>, <code>Adafruit_BMP280.h</code>, <code>time.h</code>, <code>math.h</code></li>
  <li><strong>Sampling &amp; Upload Cycle:</strong> <code>10 seconds</code></li>
  <li><strong>Wi-Fi Reconnection Interval:</strong> <code>5 seconds</code></li>
  <li><strong>BMP280 Recovery Retry Interval:</strong> <code>30 seconds</code></li>
  <li><strong>NTP Time Synchronization:</strong> Configured for Indian Standard Time (<code>UTC+05:30</code>, offset <code>19800</code> seconds); uploads are gated until valid clock sync is confirmed.</li>
</ul>

<hr />

<h2 id="calibration--signal-processing">4. Calibration &amp; Signal Processing</h2>

<h3>Soil Moisture Calibration &amp; Noise Filtering</h3>

<p>
  To suppress transient analog noise, the firmware performs an initial dummy conversion followed by <strong>20 consecutive ADC samples</strong> spaced at <code>50 ms</code> intervals. The averaged raw ADC value ($R$) is converted into a relative moisture percentage ($M$) using calibrated dry and wet boundary constants:
</p>

<ul>
  <li><strong>Dry Reference ADC ($D$):</strong> <code>2835</code></li>
  <li><strong>Wet Reference ADC ($W$):</strong> <code>1325</code></li>
</ul>

<pre><code>M = ((D - R) / (D - W)) * 100</code></pre>

<p>
  The computed percentage is strictly clamped to the interval <code>[0.0%, 100.0%]</code>. During dry-soil validation runs where raw ADC readings ranged between <code>3119</code> and <code>3125</code> ($R > D$), negative intermediate values were clamped to <code>0.0%</code>.
</p>

<h3>Environmental Range Validation</h3>

<ul>
  <li><strong>Temperature Validation:</strong> Accepted only within <code>-40.0 °C</code> to <code>85.0 °C</code>.</li>
  <li><strong>Atmospheric Pressure Validation:</strong> Raw Pascal readings are divided by <code>100</code> to convert to hectopascals (hPa) and validated within <code>300.0 hPa</code> to <code>1100.0 hPa</code>.</li>
  <li><strong>Graceful Degradation:</strong> If the BMP280 sensor is temporarily unreachable or returns out-of-bounds values, environmental keys are omitted from the JSON payload while valid soil moisture telemetry continues uninterrupted.</li>
</ul>

<hr />

<h2 id="cloud-backend--api-specification">5. Cloud Backend &amp; API Specification</h2>

<p>
  The backend service is implemented in Python using <strong>FastAPI</strong> and deployed as a public HTTPS web service on <strong>Render</strong>. Data validation is enforced via Pydantic models (<code>0 &le; raw &le; 4095</code>) prior to database insertion.
</p>

<h3>REST API Endpoints</h3>

<table>
  <thead>
    <tr>
      <th align="left">Method</th>
      <th align="left">Endpoint</th>
      <th align="left">Description</th>
      <th align="left">Success Response</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td><code>GET</code></td>
      <td><code>/</code></td>
      <td>Verifies that the FastAPI service instance is active and reachable.</td>
      <td><code>200 OK</code> (Service status)</td>
    </tr>
    <tr>
      <td><code>GET</code></td>
      <td><code>/health</code></td>
      <td>Executes a live MongoDB <code>ping</code> command to verify API and database connectivity.</td>
      <td><code>200 OK</code> <code>{"api": "ok", "database": "connected"}</code></td>
    </tr>
    <tr>
      <td><code>POST</code></td>
      <td><code>/api/v1/readings</code></td>
      <td>Validates incoming ESP32 JSON telemetry and inserts a record into MongoDB Atlas.</td>
      <td><code>201 Created</code> (Saved document ID &amp; payload)</td>
    </tr>
    <tr>
      <td><code>GET</code></td>
      <td><code>/api/v1/readings/latest</code></td>
      <td>Retrieves the most recent sensor reading sorted descending by timestamp and <code>_id</code>.</td>
      <td><code>200 OK</code> (Latest JSON telemetry document)</td>
    </tr>
  </tbody>
</table>

<h3>Sample Telemetry Payload (<code>POST /api/v1/readings</code>)</h3>

<pre><code class="language-json">{
  "device_id": "NUTRIX_001",
  "sensor": "nutrix_multiparameter",
  "raw": 2367,
  "unit": "adc",
  "moisture_percent": 31.0,
  "ph_value": 3.00,
  "temperature_c": 29.94,
  "pressure_hpa": 922.14,
  "timestamp": "2026-11-05T14:16:52+05:30"
}</code></pre>

<hr />

<h2 id="database-schema-mongodb-atlas">6. Database Schema (MongoDB Atlas)</h2>

<p>
  Cloud persistence is managed on <strong>MongoDB Atlas</strong> under the <code>NUTRIX</code> database. Connection credentials are injected via the <code>MONGODB_URI</code> environment variable on Render, isolating database secrets from edge firmware and mobile clients.
</p>

<table>
  <thead>
    <tr>
      <th align="left">Collection Name</th>
      <th align="left">Purpose</th>
      <th align="left">Key Document Attributes</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td><code>Readings</code></td>
      <td>Stores time-stamped soil and environmental telemetry</td>
      <td><code>_id</code>, <code>device_id</code>, <code>sensor</code>, <code>raw</code>, <code>unit</code>, <code>moisture_percent</code>, <code>ph_value</code>, <code>temperature_c</code>, <code>pressure_hpa</code>, <code>nitrogen_mg_kg</code>, <code>phosphorus_mg_kg</code>, <code>potassium_mg_kg</code>, <code>timestamp</code></td>
    </tr>
    <tr>
      <td><code>Devices</code></td>
      <td>Maintains registered hardware node metadata</td>
      <td><code>device_id</code>, hardware configuration, deployment status</td>
    </tr>
    <tr>
      <td><code>Recomendations</code></td>
      <td>Archives AI-generated agronomic outputs</td>
      <td>Input soil profile, recommended crops, fertilizer prescriptions, timestamp</td>
    </tr>
  </tbody>
</table>

<h3>Representative Stored Document</h3>

<pre><code class="language-json">{
  "_id": "6aec4350ae13740db4b8d353",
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

<hr />

<h2 id="ai-recommendation-engine">7. AI Recommendation Engine</h2>

<p>
  The Python analytical pipeline transforms validated sensor telemetry into actionable agronomic guidance through a multi-stage evaluation workflow:
</p>

<ol>
  <li><strong>Threshold &amp; Reference Profiling:</strong> Compares incoming soil parameters (moisture, temperature, pH, and NPK macronutrients) against crop-specific agronomic lower and upper reference bounds, classifying each metric as <em>Low</em>, <em>Within Range</em>, or <em>High</em>.</li>
  <li><strong>Crop Suitability Prediction:</strong> Evaluates the structured soil condition profile using trained Machine Learning classification models to rank crops best suited to current field conditions.</li>
  <li><strong>Fertilizer &amp; Irrigation Advisory:</strong> Cross-references measured N, P, and K levels against target crop nutrient demands to identify deficiencies or excesses and generate targeted fertilizer and irrigation recommendations.</li>
</ol>

<hr />

<h2 id="android-mobile-application">8. Android Mobile Application</h2>

<p>
  Developed natively in <strong>Kotlin</strong> using Android Studio, the NUTRIX mobile application serves as the farmer-facing decision support interface.
</p>

<ul>
  <li><strong>Live Telemetry &amp; Diagnostics:</strong> Consumes <code>GET /api/v1/readings/latest</code> to display live soil moisture, temperature, and atmospheric pressure alongside BLE probe diagnostics and manual soil test entry.</li>
  <li><strong>Agronomic Workflows:</strong> Provides farmer onboarding, crop recommendation views, NPK/pH diagnostic calculators, fertilizer dosage guidance, and weather advisories.</li>
  <li><strong>Historical Analytics &amp; Reporting:</strong> Visualizes parameter trends over time, maintains field history logs, exports diagnostic reports, and supports multi-language and measurement unit preferences.</li>
</ul>

<hr />

<h2 id="visual-documentation--screenshots">9. Visual Documentation &amp; Screenshots</h2>

<details open>
  <summary><strong>Hardware Prototype &amp; Serial Telemetry Logs</strong></summary>
  <br />
  <table>
    <tr>
      <td align="center" width="50%">
        <img src="assets/screenshots/hardware_setup.png" alt="ESP32 Hardware Prototype" width="100%" />
        <br />
        <em>ESP32, Soil Moisture Sensor &amp; BMP280 Hardware Setup</em>
      </td>
      <td align="center" width="50%">
        <img src="assets/screenshots/serial_monitor.png" alt="Arduino Serial Monitor Output" width="100%" />
        <br />
        <em>ESP32 Serial Monitor: NTP Sync &amp; HTTP 201 Upload Logs</em>
      </td>
    </tr>
  </table>
</details>

<details open>
  <summary><strong>Cloud Backend &amp; MongoDB Atlas Verification</strong></summary>
  <br />
  <table>
    <tr>
      <td align="center" width="50%">
        <img src="assets/screenshots/fastapi_health.png" alt="FastAPI Health & Swagger UI" width="100%" />
        <br />
        <em>Render FastAPI Deployment &amp; Health Endpoint Verification</em>
      </td>
      <td align="center" width="50%">
        <img src="assets/screenshots/mongodb_atlas.png" alt="MongoDB Atlas Readings Collection" width="100%" />
        <br />
        <em>MongoDB Atlas Cloud Document Storage (<code>NUTRIX.Readings</code>)</em>
      </td>
    </tr>
  </table>
</details>

<details open>
  <summary><strong>Android Application Interface</strong></summary>
  <br />
  <table>
    <tr>
      <td align="center" width="33%">
        <img src="assets/screenshots/app_dashboard.png" alt="Android Live Dashboard" width="100%" />
        <br />
        <em>Live Soil &amp; Weather Dashboard</em>
      </td>
      <td align="center" width="33%">
        <img src="assets/screenshots/app_recommendations.png" alt="Crop & Fertilizer Recommendations" width="100%" />
        <br />
        <em>AI Crop &amp; Fertilizer Advisory</em>
      </td>
      <td align="center" width="33%">
        <img src="assets/screenshots/app_history.png" alt="Historical Analytics & Reports" width="100%" />
        <br />
        <em>Field History &amp; Trend Analytics</em>
      </td>
    </tr>
  </table>
</details>

<hr />

<h2 id="verification--testing-matrix">10. Verification &amp; Testing Matrix</h2>

<table>
  <thead>
    <tr>
      <th align="left">Test ID</th>
      <th align="left">Subsystem / Verification Case</th>
      <th align="left">Expected Behavior</th>
      <th align="left">Status</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td><code>FT-01</code></td>
      <td>API Root Endpoint (<code>GET /</code>)</td>
      <td>Returns active service status response</td>
      <td><strong>Passed</strong></td>
    </tr>
    <tr>
      <td><code>FT-02</code></td>
      <td>Database Health Check (<code>GET /health</code>)</td>
      <td>Confirms API availability and MongoDB Atlas ping</td>
      <td><strong>Passed</strong></td>
    </tr>
    <tr>
      <td><code>FT-03</code></td>
      <td>Sample Payload Submission (<code>POST /api/v1/readings</code>)</td>
      <td>Validates schema and returns <code>HTTP 201</code></td>
      <td><strong>Passed</strong></td>
    </tr>
    <tr>
      <td><code>FT-04</code></td>
      <td>Latest Record Retrieval (<code>GET /api/v1/readings/latest</code>)</td>
      <td>Returns most recent stored JSON document</td>
      <td><strong>Passed</strong></td>
    </tr>
    <tr>
      <td><code>FT-05</code></td>
      <td>ESP32 Firmware Compilation</td>
      <td>Compiles cleanly in Arduino IDE with TLS &amp; sensor libraries</td>
      <td><strong>Passed</strong></td>
    </tr>
    <tr>
      <td><code>FT-06</code></td>
      <td>Soil Moisture ADC Acquisition</td>
      <td>Produces 20-sample averaged 12-bit ADC value (<code>3119–3125</code> dry test)</td>
      <td><strong>Passed</strong></td>
    </tr>
    <tr>
      <td><code>FT-07</code></td>
      <td>BMP280 Environmental Acquisition</td>
      <td>Reads valid temperature (<code>28.86–29.26 °C</code>) and pressure (<code>923.82–924.11 hPa</code>)</td>
      <td><strong>Passed</strong></td>
    </tr>
    <tr>
      <td><code>FT-08</code></td>
      <td>Live ESP32-to-Cloud Telemetry Upload</td>
      <td>Transmits JSON payload and receives <code>HTTP 201</code></td>
      <td><strong>Passed</strong></td>
    </tr>
    <tr>
      <td><code>FT-09</code></td>
      <td>Periodic Continuous Transmission</td>
      <td>Sustains consecutive uploads at 10-second intervals</td>
      <td><strong>Passed</strong></td>
    </tr>
    <tr>
      <td><code>FT-10</code></td>
      <td>TLS Certificate Verification (<code>setCACert</code>)</td>
      <td>Establishes verified HTTPS connection to Render without insecure bypass</td>
      <td><strong>Passed</strong></td>
    </tr>
    <tr>
      <td><code>FT-11</code></td>
      <td>End-to-End Hardware-to-API Retrieval</td>
      <td>Live hardware reading persisted in Atlas and retrieved via API</td>
      <td><strong>Passed</strong></td>
    </tr>
    <tr>
      <td><code>FT-12</code></td>
      <td>Android Live Cloud Telemetry Integration</td>
      <td>Displays remote cloud sensor records directly in mobile UI</td>
      <td><em>In Progress</em></td>
    </tr>
  </tbody>
</table>

<hr />

<h2 id="installation--deployment">11. Installation &amp; Deployment</h2>

<h3>1. Backend Setup (FastAPI + MongoDB Atlas)</h3>

<pre><code class="language-bash"># Clone the repository
git clone https://github.com/YOUR_GITHUB_USERNAME/NUTRIX.git
cd NUTRIX/backend

# Create and activate a virtual environment
python -m venv venv
source venv/bin/activate  # On Windows: venv\Scripts\activate

# Install dependencies
pip install -r requirements.txt

# Configure environment variable
export MONGODB_URI="mongodb+srv://&lt;username&gt;:&lt;password&gt;@&lt;cluster&gt;.mongodb.net/NUTRIX"

# Start the FastAPI server
uvicorn main:app --host 0.0.0.0 --port 8000</code></pre>

<h3>2. ESP32 Firmware Configuration</h3>

<ol>
  <li>Open the firmware sketch in <strong>Arduino IDE</strong> with ESP32 board support installed.</li>
  <li>Install required libraries: <code>Adafruit BMP280 Library</code> and <code>Adafruit Unified Sensor</code>.</li>
  <li>Configure your Wi-Fi SSID, password, target Render HTTPS endpoint URL, and root CA certificate inside the firmware configuration header.</li>
  <li>Connect the Soil Moisture sensor to <code>GPIO 34</code> and BMP280 to <code>GPIO 32 (SDA)</code> and <code>GPIO 33 (SCL)</code>, then flash the firmware at <code>115200</code> baud.</li>
</ol>

<h3>3. Android Application Setup</h3>

<ol>
  <li>Open the <code>android/</code> module in <strong>Android Studio</strong>.</li>
  <li>Set the base API URL to your deployed Render HTTPS endpoint.</li>
  <li>Sync Gradle dependencies and build the APK for Android deployment.</li>
</ol>
``` [cite: 1, 2, 4, 5, 13, 14, 15, 16, 17, 18, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72]
