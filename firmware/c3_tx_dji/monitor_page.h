// Auto-generated from configurator/dji_monitor.html — do not edit by hand.
// Regenerate with: python3 tools/embed_monitor.py
#pragma once

static const char INDEX_HTML[] PROGMEM = R"BLIPHTML(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8" />
<meta name="viewport" content="width=device-width, initial-scale=1" />
<title>DJI TX → RX Monitor</title>
<style>
  :root{
    --bg:#0b0f16; --panel:#121821; --panel2:#0e141c; --border:#263140; --border2:#1b2532;
    --fg:#e8eef6; --muted:#8b99ab; --dim:#5b6a7d;
    --accent:#3b82f6; --ok:#34d399; --warn:#f59e0b; --bad:#f87171; --purple:#a78bfa; --cyan:#22d3ee;
    --r:14px;
  }
  *{box-sizing:border-box}
  html,body{height:100%}
  body{margin:0;background:var(--bg);color:var(--fg);font:14px/1.5 -apple-system,BlinkMacSystemFont,"Segoe UI",Roboto,Helvetica,Arial,sans-serif;-webkit-font-smoothing:antialiased}
  h1{font-size:16px;margin:0;font-weight:650;letter-spacing:.01em}
  h1 small{font-weight:400;color:var(--muted);font-size:12px;margin-left:6px}
  .mono{font-family:ui-monospace,SFMono-Regular,Menlo,Consolas,monospace}
  .grow{flex:1}
  /* ---------- header ---------- */
  header{display:flex;gap:10px;align-items:center;padding:12px 20px;border-bottom:1px solid var(--border2);position:sticky;top:0;background:rgba(11,15,22,.92);backdrop-filter:blur(8px);z-index:10;flex-wrap:wrap}
  button{background:var(--accent);color:#fff;border:0;border-radius:10px;padding:9px 15px;font:inherit;font-weight:600;cursor:pointer;transition:filter .12s,opacity .12s}
  button:hover:not(:disabled){filter:brightness(1.12)}
  button.ghost{background:#18212d;border:1px solid var(--border);color:var(--fg);font-weight:500}
  button.sm{padding:6px 11px;font-size:12.5px;border-radius:8px}
  button.danger{background:#2a1517;border:1px solid #5b2a2e;color:#fca5a5;font-weight:500}
  button.ok{background:#0e2a22;border:1px solid #1f5a48;color:#6ee7b7;font-weight:500}
  button:disabled{opacity:.4;cursor:not-allowed}
  .dot{width:9px;height:9px;border-radius:50%;background:#64748b;display:inline-block;flex:none}
  .dot.live{background:var(--ok);box-shadow:0 0 0 3px rgba(52,211,153,.2)}
  .dot.sim{background:var(--accent);box-shadow:0 0 0 3px rgba(59,130,246,.2)}
  .chip{display:inline-flex;align-items:center;gap:6px;font-size:12px;padding:4px 10px;border-radius:999px;border:1px solid var(--border);color:var(--muted);white-space:nowrap}
  .chip b{color:var(--fg);font-weight:600}
  .chip.ok{border-color:#1f5a48;color:#6ee7b7;background:#0e2a2233}
  .chip.warn{border-color:#5c4317;color:#fcd34d;background:#2a1f0a55}
  .chip.bad{border-color:#5b2a2e;color:#fca5a5;background:#2a151755}
  .chip.info{border-color:#1e3a5f;color:#93c5fd;background:#0f1d3055}
  /* ---------- tabs ---------- */
  nav.tabs{display:flex;gap:6px;padding:14px 20px 0}
  .tab{background:transparent;border:1px solid transparent;color:var(--muted);font-weight:600;padding:8px 16px;border-radius:10px 10px 0 0;cursor:pointer}
  .tab:hover{color:var(--fg)}
  .tab.active{color:var(--fg);background:var(--panel);border-color:var(--border);border-bottom-color:var(--panel)}
  .tab .n{display:inline-block;min-width:18px;height:18px;line-height:18px;border-radius:9px;background:#1f2a38;color:#93c5fd;font-size:11px;margin-left:6px;text-align:center}
  .pane{display:none;padding:0 20px 28px}
  .pane.active{display:block}
  /* ---------- tip ---------- */
  .tip{display:flex;gap:10px;align-items:flex-start;margin:14px 0 0;padding:11px 14px;border-radius:12px;border:1px solid #1e3a5f;background:#0f1d3055;color:#bfdbfe;font-size:13.5px}
  .tip.warn{border-color:#5c4317;background:#2a1f0a55;color:#fde68a}
  .tip.ok{border-color:#1f5a48;background:#0e2a2244;color:#a7f3d0}
  .tip .ico{flex:none;font-size:15px;line-height:1.3}
  /* ---------- cards / grid ---------- */
  .grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(340px,1fr));gap:16px;margin-top:16px}
  .card{background:var(--panel);border:1px solid var(--border2);border-radius:var(--r);padding:16px 18px;min-width:0}
  .card.wide{grid-column:1/-1}
  .card h2{margin:0 0 4px;font-size:12px;text-transform:uppercase;letter-spacing:.08em;color:var(--muted);display:flex;align-items:center;gap:8px;font-weight:650}
  .card .sub{color:var(--dim);font-size:12px;margin:0 0 12px}
  .hint{color:var(--muted);font-size:12.5px}
  /* ---------- pads ---------- */
  .controls{display:flex;gap:22px;flex-wrap:wrap}
  .pads{display:flex;gap:18px;flex-wrap:wrap}
  .padwrap{text-align:center}
  .pad{position:relative;width:164px;height:164px;border-radius:14px;background:var(--panel2);border:1px solid var(--border);overflow:hidden;touch-action:none;user-select:none;cursor:grab}
  .pad:active{cursor:grabbing}
  .pad.readonly{cursor:default;opacity:.9}
  .pad .gridbg{position:absolute;inset:0;background-image:linear-gradient(#ffffff0b 1px,transparent 1px),linear-gradient(90deg,#ffffff0b 1px,transparent 1px);background-size:16px 16px}
  .pad .cross{position:absolute;left:50%;top:0;width:1px;height:100%;background:#ffffff14}
  .pad .cross.h{top:50%;left:0;width:100%;height:1px}
  .pad .dead{position:absolute;left:50%;top:50%;width:32px;height:32px;border:1px dashed #ffffff26;border-radius:50%;transform:translate(-50%,-50%)}
  .pad .dotp{position:absolute;width:16px;height:16px;border-radius:50%;background:var(--accent);box-shadow:0 0 14px var(--accent);transform:translate(-50%,-50%);left:50%;top:50%;pointer-events:none}
  .pad .corner{position:absolute;width:30px;height:30px;border:1px dashed #a78bfa55;border-radius:7px;pointer-events:none}
  .pad .corner.bl{left:6px;bottom:6px} .pad .corner.br{right:6px;bottom:6px}
  .padlbl{margin-top:8px;color:var(--muted);font-size:12px}
  .padlbl b{color:var(--fg);font-family:ui-monospace,Menlo,Consolas,monospace;font-weight:600}
  .side{flex:1;min-width:230px;display:flex;flex-direction:column;gap:12px}
  .btnrow{display:flex;gap:8px;flex-wrap:wrap;align-items:center}
  .swbtn{background:var(--panel2);border:1px solid var(--border);color:var(--muted);border-radius:10px;padding:9px 12px;font-size:12.5px;font-weight:600;cursor:pointer;text-align:left;line-height:1.3}
  .swbtn small{display:block;font-weight:400;color:var(--dim);font-size:11px}
  .swbtn.on{border-color:#1f5a48;background:#0e2a2244;color:#6ee7b7}
  .swbtn.on small{color:#4ade80aa}
  .swbtn.off{border-color:#3a2a2a;color:#cbd5e1}
  .swbtn:disabled{cursor:not-allowed}
  .swbtn.mini{padding:6px 10px;font-size:12px;border-radius:8px;text-align:center}
  .swbtn.inv.on{border-color:#6d4aff;background:#1f1638;color:#c4b5fd}
  .swbtn.inv:disabled{opacity:.35}
  .minisel{padding:4px 6px;font-size:12px;border-radius:7px}
  select:disabled{opacity:.45}
  select{background:var(--panel2);color:var(--fg);border:1px solid var(--border);border-radius:9px;padding:8px 9px;font:inherit;font-size:12.5px}
  label.chk{display:inline-flex;gap:6px;align-items:center;color:var(--muted);font-size:12px;cursor:pointer}
  /* ---------- meters ---------- */
  .meter{display:flex;align-items:center;gap:10px}
  .track{position:relative;flex:1;height:12px;border-radius:6px;background:var(--panel2);border:1px solid var(--border2);min-width:70px}
  .track .mid{position:absolute;top:-1px;bottom:-1px;left:50%;width:2px;background:#ffffff30}
  .track .mk{position:absolute;top:-3px;bottom:-3px;width:5px;border-radius:3px;background:var(--cyan);transform:translateX(-50%);box-shadow:0 0 8px currentColor}
  .track .range{position:absolute;top:0;bottom:0;border-radius:6px;background:#22d3ee33}
  .track .pin{position:absolute;top:-3px;bottom:-3px;width:2px;background:#e8eef6aa;transform:translateX(-50%)}
  /* ---------- RX rows ---------- */
  .rxrow{display:grid;grid-template-columns:104px 1fr 54px;gap:10px;align-items:center;padding:7px 0;border-bottom:1px solid var(--border2)}
  .rxrow:last-child{border-bottom:0}
  .rxrow .lbl{font-size:12.5px;color:var(--muted);white-space:nowrap}
  .rxrow .lbl b{color:var(--fg);font-family:ui-monospace,Menlo,Consolas,monospace;font-weight:600;margin-right:4px}
  .rxrow .val{font:600 13px ui-monospace,Menlo,Consolas,monospace;text-align:right}
  .rxrow .note{grid-column:1/-1;font-size:11.5px;color:var(--dim);margin:-4px 0 0 114px}
  .rxrow .note.hot{color:#93c5fd}
  .sep{height:1px;background:var(--border2);margin:3px 0}
  /* ---------- FC view ---------- */
  .modebox{padding:14px 16px;border-radius:12px;background:var(--panel2);border:1px solid var(--border2)}
  .modebox .k{font-size:11px;text-transform:uppercase;letter-spacing:.08em;color:var(--dim)}
  .modebox .m{font:700 26px ui-monospace,Menlo,Consolas,monospace;margin:2px 0}
  .modebox .n{font-size:12px;color:var(--muted)}
  .modebox.loiter{border-color:#1f5a48} .modebox.loiter .m{color:var(--ok)}
  .modebox.stab{border-color:#5c4317} .modebox.stab .m{color:var(--warn)}
  .modebox.fs{border-color:#5b2a2e} .modebox.fs .m{color:var(--bad)}
  .modebox.off .m{color:var(--muted)}
  .kv{display:grid;grid-template-columns:110px 1fr;gap:7px 12px;margin-top:12px;font-size:13px;align-items:baseline}
  .kv .k{color:var(--muted);font-size:12px}
  .kv .v{font-weight:600}
  .explain{margin:12px 0 0;padding:10px 12px;border-radius:10px;background:var(--panel2);border:1px solid var(--border2);color:var(--muted);font-size:12.5px}
  /* ---------- packet / graph / log ---------- */
  .pkt{background:var(--panel2);border:1px solid var(--border2);border-radius:10px;padding:10px 12px;font-size:12px;line-height:1.6;word-break:break-all}
  canvas{width:100%;height:180px;background:var(--panel2);border:1px solid var(--border2);border-radius:10px;display:block}
  .legend{display:flex;gap:16px;flex-wrap:wrap;font-size:12px;color:var(--muted);margin-top:8px}
  .sw{width:10px;height:10px;border-radius:3px;display:inline-block;margin-right:5px}
  details.logbox{margin-top:16px;background:var(--panel);border:1px solid var(--border2);border-radius:var(--r);padding:10px 16px}
  details.logbox summary{cursor:pointer;color:var(--muted);font-size:12px;text-transform:uppercase;letter-spacing:.08em;font-weight:650;padding:4px 0}
  .log{height:170px;overflow:auto;background:var(--panel2);border:1px solid var(--border2);border-radius:10px;padding:8px 10px;font:12px/1.55 ui-monospace,Menlo,Consolas,monospace;color:var(--muted);white-space:pre-wrap;margin-top:8px}
  /* ---------- calibrate ---------- */
  .calwrap{display:grid;grid-template-columns:repeat(auto-fit,minmax(340px,1fr));gap:16px;margin-top:16px}
  .stepno{display:inline-flex;align-items:center;justify-content:center;width:22px;height:22px;border-radius:50%;background:#1e3a5f;color:#93c5fd;font-size:12px;font-weight:700;flex:none}
  .card h2 .stepno{margin-right:2px}
  .caltable{width:100%;border-collapse:collapse;margin-top:10px;font-size:12.5px}
  .caltable th{font-weight:500;color:var(--dim);text-align:right;padding:4px 6px;font-size:11px;text-transform:uppercase;letter-spacing:.05em}
  .caltable td{padding:6px;border-top:1px solid var(--border2);text-align:right;font-family:ui-monospace,Menlo,Consolas,monospace}
  .caltable th:first-child,.caltable td:first-child{text-align:left;font-family:inherit;color:var(--muted)}
  .caltable td.ok{color:var(--ok)} .caltable td.warn{color:var(--warn)} .caltable td.dim{color:var(--dim)}
  .calactions{display:flex;gap:8px;flex-wrap:wrap;margin-top:12px;align-items:center}
  .callout{margin-top:16px;padding:12px 14px;border-radius:12px;border:1px solid var(--border);background:var(--panel);font-size:13px;color:var(--muted);display:flex;gap:10px;align-items:center;flex-wrap:wrap}
  .callout.warn{border-color:#5c4317;color:#fde68a;background:#2a1f0a44}
  .callout.ok{border-color:#1f5a48;color:#a7f3d0;background:#0e2a2244}
  .countdown{font:600 13px ui-monospace,Menlo,Consolas,monospace;color:var(--warn)}
  .hidden{display:none !important}
  @media (max-width:720px){ .pads{justify-content:center} .pad{width:150px;height:150px} }
</style>
</head>
<body>
<header>
  <span class="dot" id="dot"></span>
  <h1>DJI TX → RX Monitor <small>self-centring sticks · Loiter &amp; Stabilize</small></h1>
  <span class="chip info" id="modeBadge">Simulator</span>
  <span class="chip" id="stateBadge">DISARMED</span>
  <span class="grow"></span>
  <button id="connect">Connect TX/RX</button>
  <button id="connectWifi" class="ghost" title="Join Wi-Fi “BLIP-TX” (pass blip1234) and open http://192.168.4.1 — or click here from this page to reach the TX at 192.168.4.1">Wi-Fi TX</button>
  <button id="disconnect" class="ghost" disabled>Disconnect</button>
  <button id="toSim" class="ghost">Simulator</button>
</header>

<nav class="tabs">
  <button class="tab active" id="tabBtnMonitor">Monitor</button>
  <button class="tab" id="tabBtnCalibrate">Calibrate <span class="n" id="calStepBadge">2</span></button>
</nav>

<!-- ================= MONITOR ================= -->
<section class="pane active" id="paneMonitor">
  <div class="tip" id="tip"><span class="ico">💡</span><span id="tipText">Loading…</span></div>

  <div class="grid">
    <!-- TX controls -->
    <div class="card">
      <h2>TX · sticks &amp; switches</h2>
      <p class="sub" id="simHint">Simulator — drag the pads, click the switches.</p>
      <div class="controls">
        <div class="pads">
          <div class="padwrap">
            <div class="pad" id="padL"><div class="gridbg"></div><div class="cross"></div><div class="cross h"></div>
              <div class="dead"></div><div class="corner bl"></div><div class="corner br"></div><div class="dotp" id="dotL"></div></div>
            <div class="padlbl">Left stick · yaw <b id="lx">0%</b> · throttle <b id="ly">0%</b></div>
          </div>
          <div class="padwrap">
            <div class="pad" id="padR"><div class="gridbg"></div><div class="cross"></div><div class="cross h"></div>
              <div class="dead"></div><div class="corner bl"></div><div class="corner br"></div><div class="dotp" id="dotR"></div></div>
            <div class="padlbl">Right stick · roll <b id="rxv">0%</b> · pitch <b id="ryv">0%</b></div>
          </div>
        </div>
        <div class="side">
          <div class="btnrow">
            <label class="chk"><input type="checkbox" id="acL" checked> left springs back</label>
            <label class="chk"><input type="checkbox" id="acR" checked> right springs back</label>
          </div>
          <div class="btnrow">
            <span class="hint">invert axis</span>
            <button class="swbtn mini inv" id="invBtn0" title="Invert J1.X">J1.X</button>
            <button class="swbtn mini inv" id="invBtn1" title="Invert J1.Y">J1.Y</button>
            <button class="swbtn mini inv" id="invBtn2" title="Invert J2.X">J2.X</button>
            <button class="swbtn mini inv" id="invBtn3" title="Invert J2.Y">J2.Y</button>
          </div>
          <div class="btnrow" id="fmapRow">
            <span class="hint">stick map</span>
            <label class="hint">roll <select id="fmSel0" class="minisel"></select></label>
            <label class="hint">pitch <select id="fmSel1" class="minisel"></select></label>
            <label class="hint">throttle <select id="fmSel2" class="minisel"></select></label>
            <label class="hint">yaw <select id="fmSel3" class="minisel"></select></label>
          </div>
          <div class="hint" id="mapHint"></div>
          <div class="btnrow">
            <button class="swbtn" id="pillSW1">SW1 · profile<small>open → Loiter</small></button>
            <button class="swbtn" id="pillSW2">SW2 · arm<small>disarmed</small></button>
          </div>
          <div class="btnrow">
            <button class="swbtn" id="cscBtn">▶ CSC arm gesture<small>both sticks to bottom corners, 2 s</small></button>
          </div>
          <div class="btnrow">
            <select id="armStyle" title="arm style (simulator only)">
              <option value="switch">arm:switch — CH6 arm switch (RC6_OPTION=41)</option>
              <option value="rudder">arm:rudder — TX sends yaw stick command (old APM2)</option>
            </select>
          </div>
          <div class="btnrow">
            <span class="hint">TX power</span>
            <select id="txpSel" title="ESP-NOW transmit power, saved on the TX. Lower = cooler, less range.">
              <option value="8.5">8.5 dBm · cool (default)</option>
              <option value="11.0">11 dBm</option>
              <option value="15.0">15 dBm</option>
              <option value="19.5">19.5 dBm · max range (hot)</option>
            </select>
          </div>
        </div>
      </div>
    </div>

    <!-- RX receives -->
    <div class="card">
      <h2>RX receives <span class="chip" style="font-weight:500">6 PPM channels</span></h2>
      <p class="sub">Exactly what the ESP8266 RX turns into PPM for the flight controller (1000–2000 µs).</p>
      <div id="rxrows"></div>
    </div>

    <!-- Flight controller view -->
    <div class="card">
      <h2>Flight controller sees</h2>
      <p class="sub">How ArduPilot interprets CH5, CH6 and CH3.</p>
      <div class="modebox off" id="modeBox">
        <div class="k">flight mode · CH5</div>
        <div class="m" id="fcMode">—</div>
        <div class="n" id="fcModeNote"></div>
      </div>
      <div class="kv">
        <div class="k">CH6 arm switch</div><div class="v" id="fcArm">—</div>
        <div class="k">CH3 throttle</div><div class="v" id="fcThr">—</div>
        <div class="k">Link</div><div class="v" id="fcLink">—</div>
        <div class="k">TX state</div><div class="v" id="fcState">—</div>
      </div>
      <p class="explain" id="fcExplain"></p>
    </div>

    <!-- Packet -->
    <div class="card">
      <h2>Packet on the wire</h2>
      <p class="sub">ESP-NOW · Wi-Fi channel 1 · 100 Hz · 18 bytes</p>
      <div class="pkt mono" id="pktHex">—</div>
      <p class="hint" style="margin:10px 0 0">
        <span class="mono">magic 0x52C7A5E1</span> (4 B) · <span class="mono">ch[6]</span> uint16 LE (12 B) · <span class="mono">crc16/MODBUS</span> (2 B)<br>
        <span id="pktCrc"></span>
      </p>
    </div>

    <!-- Timeline -->
    <div class="card wide">
      <h2>Timeline <span class="chip" style="font-weight:500">last 15 s</span></h2>
      <canvas id="graph" width="1200" height="180"></canvas>
      <div class="legend">
        <span><span class="sw" style="background:var(--cyan)"></span>CH3 throttle</span>
        <span><span class="sw" style="background:var(--purple)"></span>CH5 mode — 1500 Loiter · 2000 Stabilize · 1000 failsafe (RTL)</span>
        <span><span class="sw" style="background:var(--warn)"></span>CH6 arm — 2000 armed · 1000 disarmed</span>
        <span>dashed vertical = state change</span>
      </div>
    </div>
  </div>

  <details class="logbox" id="logBox">
    <summary>Serial log <span style="text-transform:none;letter-spacing:0;font-weight:400;color:var(--dim)">— raw lines from the board</span></summary>
    <div class="log" id="log">Simulator running. Press “Connect TX/RX” and pick the C3 usbmodem port (TX: c3_tx_dji / c3_tx_rc) or the RX usb-serial port (Chrome/Edge).</div>
  </details>
</section>

<!-- ================= CALIBRATE ================= -->
<section class="pane" id="paneCalibrate">
  <div class="callout" id="calNotice">
    <span class="ico">🎛️</span>
    <span id="calNoticeText">Calibration talks to the real transmitter. Connect the C3 SuperMini (usbmodem port running <b>c3_tx_dji</b>) to calibrate its sticks.</span>
    <button class="sm" id="calConnectBtn">Connect TX</button>
  </div>
  <div class="callout warn hidden" id="calWarn">⚠ The TX replied <b class="mono">err: unknown cmd</b> — its firmware is older than these calibration / invert commands. Reflash <b class="mono">firmware/c3_tx_dji</b> and reconnect.</div>
  <div class="callout hidden" id="calReply"><span class="ico">📨</span><span id="calReplyText" class="mono" style="font-size:12px"></span></div>

  <div class="calwrap">
    <!-- Step 1 -->
    <div class="card">
      <h2><span class="stepno">1</span> Set the centre point</h2>
      <p class="sub">Let both sticks rest in the middle (the springs do it) and press the button. The TX averages 32 samples per axis and saves the centre to its flash.</p>
      <table class="caltable">
        <thead><tr><th>Axis</th><th>raw ADC now</th><th>stored centre</th><th>offset</th></tr></thead>
        <tbody id="calCentreRows"></tbody>
      </table>
      <div class="calactions">
        <button id="calCentreBtn" disabled>Set centre from current sticks</button>
        <button class="ghost sm" id="calRefreshBtn" disabled>Re-read calibration</button>
      </div>
    </div>

    <!-- Step 2 -->
    <div class="card">
      <h2><span class="stepno">2</span> Capture the far points</h2>
      <p class="sub">Press <b>Start capture</b>, then roll both sticks in full circles until every axis has reached all of its extremes (up, down, left, right). Press <b>Finish &amp; save</b> — or it saves by itself after 15 s.</p>
      <table class="caltable">
        <thead><tr><th>Axis</th><th>min</th><th>max</th><th>pos span</th><th>neg span</th><th></th></tr></thead>
        <tbody id="calFarRows"></tbody>
      </table>
      <div class="calactions">
        <button id="calFarBtn" disabled>Start capture</button>
        <button class="ok" id="calDoneBtn" disabled>Finish &amp; save</button>
        <button class="ghost sm" id="calAbortBtn" disabled>Cancel</button>
        <span class="countdown" id="calCountdown"></span>
      </div>
      <p class="hint" style="margin:10px 0 0">An axis is accepted if it moved at least <b>150 counts</b> each side of centre; otherwise its previous span is kept.</p>
    </div>

    <!-- Current calibration -->
    <div class="card">
      <h2>Current calibration <span class="chip" style="font-weight:500" id="calSourceChip">defaults</span></h2>
      <p class="sub">Saved on the TX in NVS — survives reboots. These numbers are what the firmware maps your raw ADC to the 1000–2000 channel range.</p>
      <table class="caltable">
        <thead><tr><th>Axis</th><th>centre</th><th>pos span → 2000</th><th>neg span → 1000</th></tr></thead>
        <tbody id="calStoredRows"></tbody>
      </table>
      <div class="calactions">
        <button class="danger sm" id="calResetBtn" disabled>Reset to defaults (centre 2048, 900 / 1200)</button>
      </div>
      <p class="hint" style="margin:10px 0 0">“Reset to defaults” restores spans 900 / 1200 and re-samples the centre at the current stick position. Deadzone stays ±15 counts.</p>
    </div>
  </div>
</section>

<script>
"use strict";
const $ = s => document.querySelector(s);
const clamp = (v, a, b) => Math.max(a, Math.min(b, v));
const AXES = ["J1.X", "J1.Y", "J2.X", "J2.Y"];      // physical axes: 0=J1.X 1=J1.Y 2=J2.X 3=J2.Y
const AXIS_LBL = ["J1.X", "J1.Y", "J2.X", "J2.Y"];
const FM_NAMES = ["roll", "pitch", "throttle", "yaw"];
// Stick map: which physical axis feeds each function — [roll, pitch, throttle, yaw].
// Default = "swap throttle with yaw, rudder with pitch": roll=J2.X, pitch=J1.Y, throttle=J1.X, yaw=J2.Y
// (the old Mode-2 layout was [2, 3, 1, 0]). Must always be a permutation of 0..3.
const AXIS_MAP_DEFAULT = [2, 1, 0, 3];

const logEl = $("#log");
function log(s) {
  logEl.textContent += s + "\n";
  if (logEl.textContent.length > 40000) logEl.textContent = logEl.textContent.slice(-20000);
  logEl.scrollTop = logEl.scrollHeight;
}

/* ------------------------------------------------------------------ */
/* constants mirrored from firmware/c3_tx_dji/c3_tx_dji.ino             */
/* ------------------------------------------------------------------ */
const FW = { CENTER_GATE: 150, CSC_CORNER: 850, CSC_HOLD_MS: 2000, PULSE_MS: 2000, COLL_RATE: 400, LOITER_RAMP_MS: 500, CAL_MIN_SPAN: 150, CAL_CAPTURE_MS: 15000 };
const ST = { DISARMED: 0, RUDDER_ARM: 1, ARMED_WAIT: 2, ARMED_LIVE: 3, RUDDER_DISARM: 4 };
const ST_NAME = ["DISARMED", "RUDDER_ARM", "WAIT_CENTRE", "ARMED", "RUDDER_DISARM"];
const CH_LABEL = ["CH1 roll", "CH2 pitch", "CH3 throttle", "CH4 yaw", "CH5 mode", "CH6 arm"];
const GRAPH_MS = 15000;
const CAL_DEFAULTS = { c: [2048, 2048, 2048, 2048], pos: [900, 900, 900, 900], neg: [1200, 1200, 1200, 1200] };

/* ------------------------------------------------------------------ */
/* state                                                               */
/* ------------------------------------------------------------------ */
const UI = { mode: "sim" };                               // "sim" | "live"
const stick = { lx: 0, ly: 0, rx: 0, ry: 0 };             // per-mille (-1000..1000)

const sim = {
  axis: [0, 0, 0, 0],                     // physical axes J1.X, J1.Y, J2.X, J2.Y
  f: [0, 0, 0, 0],                        // functional axes roll, pitch, throttle, yaw
  fmap: AXIS_MAP_DEFAULT.slice(),
  state: ST.DISARMED, armedStab: false, stateSince: 0, thrUs: 1000,
  sw1Closed: false, sw2Down: false, sw2Prev: 1,
  cscActive: false, cscFired: false, cscSince: 0,
  armStyle: "switch",
  ch: [1500, 1500, 1000, 1500, 1500, 1000],
  stName: "DISARMED", profile: "loiter",
  demo: null, lastAutoArm: 0, autoArm: true,
  inv: [0, 0, 0, 0],
};

const live = {
  ch: [1500, 1500, 1000, 1500, 1000, 1000],
  source: null,             // "TX" | "RX"
  state: null, profile: null, armStyle: null,
  link: null, good: 0, bad: 0,
  raw: [2048, 2048, 2048, 2048], mv: [0, 0, 0, 0], hasRaw: false,
  cal: { c: CAL_DEFAULTS.c.slice(), pos: CAL_DEFAULTS.pos.slice(), neg: CAL_DEFAULTS.neg.slice() },
  calFromDevice: false,
  inv: [0, 0, 0, 0],
  invFromDevice: false,
  fmap: AXIS_MAP_DEFAULT.slice(),
  fmapFromDevice: false,
  via: null,              // "serial" | "wifi" while live
  wifiBase: "",
  txp: null,              // TX power in dBm from `txp: 8.5`
  synced: false,          // asked the TX for cal? / inv? on this connection
  lastReply: "",          // last cal: / inv: / err: line from the TX
  calOld: false,          // TX answered "err: unknown cmd" → old firmware
  lastLineAt: 0,
};

const cal = {
  capturing: false, startedAt: 0, leftMs: null,
  min: [4095, 4095, 4095, 4095], max: [0, 0, 0, 0],
};

/* ------------------------------------------------------------------ */
/* simulator — same state machine as c3_tx_dji                         */
/* ------------------------------------------------------------------ */
function isArmedState(s) { return s === ST.RUDDER_ARM || s === ST.ARMED_WAIT || s === ST.ARMED_LIVE; }
function allCentred(ax) { return ax.every(v => Math.abs(v) <= FW.CENTER_GATE); }
// f = [roll, pitch, throttle, yaw] (already mapped through fmap)
function cscHeld(f) {
  return f[2] <= -FW.CSC_CORNER && f[1] <= -FW.CSC_CORNER &&
         Math.abs(f[3]) >= FW.CSC_CORNER && Math.abs(f[0]) >= FW.CSC_CORNER &&
         ((f[3] > 0) !== (f[0] > 0));
}
function simStabNow() { return (isArmedState(sim.state) || sim.state === ST.RUDDER_DISARM) ? sim.armedStab : sim.sw1Closed; }
function simToggleArm(now) {
  if (isArmedState(sim.state)) {
    if (sim.armStyle === "rudder" && sim.state !== ST.RUDDER_ARM) sim.state = ST.RUDDER_DISARM;
    else sim.state = ST.DISARMED;
  } else {
    sim.armedStab = sim.sw1Closed;
    sim.state = (sim.armStyle === "rudder") ? ST.RUDDER_ARM : ST.ARMED_WAIT;
  }
  sim.thrUs = 1000;
  sim.stateSince = now;
}
function simStep(now, dt) {
  const f = sim.f;            // [roll, pitch, throttle, yaw]
  let toggle = false;
  const sw2 = sim.sw2Down ? 0 : 1;
  if (sim.sw2Prev === 1 && sw2 === 0) toggle = true;
  sim.sw2Prev = sw2;

  if (cscHeld(f)) {
    if (!sim.cscActive) { sim.cscActive = true; sim.cscSince = now; sim.cscFired = false; }
    if (!sim.cscFired && (now - sim.cscSince) >= FW.CSC_HOLD_MS) { sim.cscFired = true; toggle = true; }
  } else { sim.cscActive = false; sim.cscFired = false; }

  if (toggle) simToggleArm(now);

  switch (sim.state) {
    case ST.RUDDER_ARM:
      if (now - sim.stateSince >= FW.PULSE_MS) { sim.state = ST.ARMED_WAIT; sim.stateSince = now; }
      break;
    case ST.ARMED_WAIT:
      if (allCentred(f)) { sim.state = ST.ARMED_LIVE; sim.stateSince = now; sim.thrUs = 1000; }
      break;
    case ST.RUDDER_DISARM:
      if (now - sim.stateSince >= FW.PULSE_MS) { sim.state = ST.DISARMED; sim.stateSince = now; }
      break;
    case ST.ARMED_LIVE:
      if (sim.armedStab) {
        sim.thrUs += (f[2] / 1000) * FW.COLL_RATE * (dt / 1000);
        sim.thrUs = clamp(sim.thrUs, 1000, 2000);
      } else {
        const target = 1500 + f[2] * 0.5;
        const blend = Math.min(1, (now - sim.stateSince) / FW.LOITER_RAMP_MS);
        sim.thrUs = 1000 + (target - 1000) * blend;
      }
      break;
    default: sim.thrUs = 1000; break;
  }

  const stab = simStabNow();
  const mode = stab ? 2000 : 1500;
  const armCh = (sim.armStyle === "switch" && isArmedState(sim.state)) ? 2000 : 1000;
  let ch;
  switch (sim.state) {
    case ST.RUDDER_ARM:    ch = [1500, 1500, 1000, 2000, mode, armCh]; break;
    case ST.RUDDER_DISARM: ch = [1500, 1500, 1000, 1000, mode, armCh]; break;
    case ST.ARMED_WAIT:    ch = [1500, 1500, 1000, 1500, mode, armCh]; break;
    case ST.ARMED_LIVE:    ch = [1500 + f[0] / 2, 1500 + f[1] / 2, Math.round(sim.thrUs), 1500 + f[3] / 2, mode, armCh]; break;
    default:               ch = [1500 + f[0] / 2, 1500 + f[1] / 2, 1000, 1500 + f[3] / 2, mode, 1000];
  }
  sim.ch = ch;
  sim.profile = stab ? "collective" : "loiter";
  sim.stName = ST_NAME[sim.state];
}
function simPressSW2() {
  if (sim.sw2Down) return;
  sim.sw2Down = true;
  setTimeout(() => { sim.sw2Down = false; }, 140);
}

/* ------------------------------------------------------------------ */
/* DOM builders                                                        */
/* ------------------------------------------------------------------ */
const rxRowsEl = $("#rxrows");
for (let i = 0; i < 6; i++) {
  if (i === 4) { const s = document.createElement("div"); s.className = "sep"; rxRowsEl.appendChild(s); }
  const name = CH_LABEL[i].split(" ");
  const d = document.createElement("div");
  d.className = "rxrow";
  d.innerHTML = `<div class="lbl"><b>${name[0]}</b>${name.slice(1).join(" ")}</div>
    <div class="track"><div class="mid"></div><div class="mk" id="rxMk_${i}" style="left:50%"></div></div>
    <div class="val" id="rxV_${i}">—</div>
    <div class="note" id="rxN_${i}"></div>`;
  rxRowsEl.appendChild(d);
}

/* calibration tables */
function calTableRow(idPrefix, cells) {
  return `<tr><td>${AXIS_LBL[cells.i]}</td>` + cells.td.map((c, k) => `<td id="${idPrefix}_${k}" class="${c.cls || "dim"}">${c.txt}</td>`).join("") + `</tr>`;
}
$("#calCentreRows").innerHTML = [0, 1, 2, 3].map(i =>
  `<tr><td>${AXIS_LBL[i]}</td><td id="calC_raw_${i}" class="dim">—</td><td id="calC_ctr_${i}" class="dim">—</td><td id="calC_off_${i}" class="dim">—</td></tr>`).join("");
$("#calFarRows").innerHTML = [0, 1, 2, 3].map(i =>
  `<tr><td>${AXIS_LBL[i]}</td><td id="calF_min_${i}" class="dim">—</td><td id="calF_max_${i}" class="dim">—</td><td id="calF_pos_${i}" class="dim">—</td><td id="calF_neg_${i}" class="dim">—</td><td id="calF_ok_${i}" class="dim">·</td></tr>`).join("");
$("#calStoredRows").innerHTML = [0, 1, 2, 3].map(i =>
  `<tr><td>${AXIS_LBL[i]}</td><td id="calS_c_${i}" class="dim">—</td><td id="calS_pos_${i}" class="dim">—</td><td id="calS_neg_${i}" class="dim">—</td></tr>`).join("");

/* ------------------------------------------------------------------ */
/* pads                                                                */
/* ------------------------------------------------------------------ */
function setupPad(padEl, onChange) {
  let active = false;
  function fromEvent(e) {
    const r = padEl.getBoundingClientRect();
    const nx = clamp(((e.clientX - r.left) / r.width - 0.5) * 2.2, -1, 1);
    const ny = clamp((0.5 - (e.clientY - r.top) / r.height) * 2.2, -1, 1);
    onChange(Math.round(nx * 1000), Math.round(ny * 1000));
  }
  padEl.addEventListener("pointerdown", e => {
    if (UI.mode !== "sim") return;
    sim.autoArm = false; active = true; sim.demo = null;
    padEl.setPointerCapture(e.pointerId); fromEvent(e);
  });
  padEl.addEventListener("pointermove", e => { if (active && UI.mode === "sim") fromEvent(e); });
  function up() {
    if (!active) return;
    active = false;
    const auto = padEl === $("#padL") ? $("#acL").checked : $("#acR").checked;
    if (auto) onChange(0, 0);
  }
  padEl.addEventListener("pointerup", up);
  padEl.addEventListener("pointercancel", up);
}
setupPad($("#padL"), (x, y) => { stick.lx = x; stick.ly = y; });
setupPad($("#padR"), (x, y) => { stick.rx = x; stick.ry = y; });

$("#pillSW1").addEventListener("click", () => { if (UI.mode === "sim") { sim.autoArm = false; sim.sw1Closed = !sim.sw1Closed; } });
$("#pillSW2").addEventListener("click", () => { if (UI.mode === "sim") { sim.autoArm = false; simPressSW2(); } });
$("#armStyle").addEventListener("change", e => { sim.armStyle = e.target.value; log("sim: arm style -> " + sim.armStyle); });

$("#txpSel").addEventListener("change", async e => {
  if (UI.mode === "live" && live.source === "TX") {
    live.txp = parseFloat(e.target.value);
    await sendSerial("txp:" + e.target.value);
  }
});

/* per-axis invert: simulator toggles locally, live TX sends `inv:0,1,0,1` (saved in NVS) */
const invBtns = [0, 1, 2, 3].map(i => $("#invBtn" + i));
invBtns.forEach((b, i) => b.addEventListener("click", async () => {
  if (UI.mode === "sim") {
    sim.autoArm = false;
    sim.inv[i] = sim.inv[i] ? 0 : 1;
    log("sim: invert " + AXES[i] + " -> " + (sim.inv[i] ? "ON" : "off"));
  } else if (UI.mode === "live" && live.source === "TX") {
    const arr = live.inv.slice();
    arr[i] = arr[i] ? 0 : 1;
    live.inv = arr;                       // optimistic; the TX confirms with `inv: ...`
    await sendSerial("inv:" + arr.join(","));
  }
}));
$("#cscBtn").addEventListener("click", () => {
  if (UI.mode !== "sim") { log("CSC demo is simulator-only — in live mode move the real sticks."); return; }
  sim.autoArm = false;
  // physical axes: throttle down, pitch down, roll at -900, yaw at +900
  const a = [0, 0, 0, 0];
  a[sim.fmap[2]] = -1000;   // throttle
  a[sim.fmap[1]] = -1000;   // pitch
  a[sim.fmap[0]] = -900;    // roll
  a[sim.fmap[3]] = 900;     // yaw (opposite sign to roll)
  sim.demo = { until: performance.now() + 2300, v: a };
  log("sim: CSC gesture — throttle + pitch down, roll/yaw opposite corners for 2 s");
});

/* stick map selects: live TX (USB or Wi-Fi) sends `axis:r,p,t,y` (saved in NVS); sim toggles locally */
const fmSels = [0, 1, 2, 3].map(i => $("#fmSel" + i));
fmSels.forEach((sel, i) => {
  sel.innerHTML = AXIS_SRC_NAMES().map((n, k) => `<option value="${k}">${n}</option>`).join("");
  sel.addEventListener("change", async () => {
    const cur = (UI.mode === "sim" ? sim.fmap : live.fmap).slice();
    const next = cur.slice();
    next[i] = parseInt(sel.value, 10);
    if (new Set(next).size !== 4) {
      log("stick map: each axis can only be used once — reverting");
      sel.value = cur[i];
      return;
    }
    if (UI.mode === "sim") {
      sim.autoArm = false;
      sim.fmap = next;
      log("sim: stick map → " + next.map((v, k) => FM_NAMES[k] + "=" + AXES[v]).join(" "));
    } else if (UI.mode === "live" && live.source === "TX") {
      live.fmap = next;
      await sendSerial("axis:" + next.join(","));
    }
  });
});
function AXIS_SRC_NAMES() { return AXES; }

/* tabs */
function showTab(name) {
  const mon = name === "monitor";
  $("#tabBtnMonitor").classList.toggle("active", mon);
  $("#tabBtnCalibrate").classList.toggle("active", !mon);
  $("#paneMonitor").classList.toggle("active", mon);
  $("#paneCalibrate").classList.toggle("active", !mon);
}
$("#tabBtnMonitor").addEventListener("click", () => showTab("monitor"));
$("#tabBtnCalibrate").addEventListener("click", () => showTab("calibrate"));

/* ------------------------------------------------------------------ */
/* packet bytes                                                        */
/* ------------------------------------------------------------------ */
function crc16(buf, len) {
  let crc = 0xFFFF;
  for (let i = 0; i < len; i++) {
    crc ^= buf[i];
    for (let b = 0; b < 8; b++) crc = (crc & 1) ? ((crc >> 1) ^ 0xA001) : (crc >> 1);
  }
  return crc & 0xFFFF;
}
function rcPacket(ch) {
  const b = new Uint8Array(18);
  const dv = new DataView(b.buffer);
  dv.setUint32(0, 0x52C7A5E1, true);
  for (let i = 0; i < 6; i++) dv.setUint16(4 + i * 2, ch[i] & 0xFFFF, true);
  dv.setUint16(16, crc16(b, 16), true);
  return b;
}
function hex(b) { return Array.from(b, x => x.toString(16).padStart(2, "0").toUpperCase()).join(" "); }

/* ------------------------------------------------------------------ */
/* ArduPilot interpretation                                            */
/* ------------------------------------------------------------------ */
function fcModeFromCh5(v) {
  if (v <= 1230) return { name: "RTL", cls: "fs", note: "CH5 = " + v + " → FLTMODE1 — the receiver failsafe value" };
  if (v < 1400) return { name: "FLTMODE2", cls: "off", note: "CH5 = " + v + " → FLTMODE2" };
  if (v < 1490) return { name: "FLTMODE3", cls: "off", note: "CH5 = " + v + " → FLTMODE3" };
  if (v < 1630) return { name: "Loiter", cls: "loiter", note: "CH5 = " + v + " → FLTMODE4 — centre = hold altitude, stick = climb / descend rate" };
  if (v < 1750) return { name: "FLTMODE5", cls: "off", note: "CH5 = " + v + " → FLTMODE5" };
  return { name: "Stabilize", cls: "stab", note: "CH5 = " + v + " → FLTMODE6 — manual throttle (TX collective profile)" };
}

/* ------------------------------------------------------------------ */
/* timeline                                                            */
/* ------------------------------------------------------------------ */
const series = [];
let lastSample = 0;
function pushSample(now, ch, state) {
  if (now - lastSample < 40) return;
  lastSample = now;
  series.push({ t: now, ch3: ch[2], ch5: ch[4], ch6: ch[5], state: state || "" });
  while (series.length && now - series[0].t > GRAPH_MS) series.shift();
}
const canvas = $("#graph"), ctx = canvas.getContext("2d");
function drawGraph(now) {
  const W = canvas.width, H = canvas.height;
  ctx.clearRect(0, 0, W, H);
  const padL = 46, padR = 12, padT = 12, padB = 22;
  const gx = W - padL - padR, gy = H - padT - padB;
  const yOf = v => padT + gy * (1 - (clamp(v, 1000, 2000) - 1000) / 1000);
  ctx.font = "11px ui-monospace, Menlo, Consolas, monospace";
  ctx.textAlign = "right"; ctx.textBaseline = "middle";
  for (const v of [1000, 1250, 1500, 1750, 2000]) {
    ctx.strokeStyle = v === 1500 ? "#ffffff2e" : "#ffffff10";
    ctx.beginPath(); ctx.moveTo(padL, yOf(v)); ctx.lineTo(W - padR, yOf(v)); ctx.stroke();
    ctx.fillStyle = "#8b99ab"; ctx.fillText(String(v), padL - 6, yOf(v));
  }
  const t1 = now, t0 = now - GRAPH_MS;
  const xOf = t => padL + gx * clamp((t - t0) / GRAPH_MS, 0, 1);
  ctx.textAlign = "center"; ctx.fillStyle = "#5b6a7d"; ctx.textBaseline = "top";
  for (let s = 0; s <= 15; s += 5) ctx.fillText(s === 0 ? "now" : ("-" + s + "s"), xOf(t1 - s * 1000), H - padB + 5);
  if (series.length < 2) return;
  let prevState = null;
  for (const s of series) {
    if (s.state && s.state !== prevState) {
      prevState = s.state;
      const x = xOf(s.t);
      ctx.strokeStyle = s.state === "ARMED" ? "#34d39955" : s.state === "DISARMED" ? "#8b99ab44" : "#f59e0b55";
      ctx.setLineDash([3, 3]);
      ctx.beginPath(); ctx.moveTo(x, padT); ctx.lineTo(x, padT + gy); ctx.stroke();
      ctx.setLineDash([]);
      ctx.save(); ctx.translate(x + 3, padT + 1); ctx.fillStyle = "#8b99ab"; ctx.textAlign = "left";
      ctx.font = "10px ui-monospace, Menlo, Consolas, monospace"; ctx.fillText(s.state, 0, 0); ctx.restore();
    }
  }
  const line = (key, color, w) => {
    ctx.strokeStyle = color; ctx.lineWidth = w; ctx.beginPath();
    let started = false;
    for (const s of series) { const x = xOf(s.t), y = yOf(s[key]); if (!started) { ctx.moveTo(x, y); started = true; } else ctx.lineTo(x, y); }
    ctx.stroke();
  };
  line("ch5", "#a78bfa", 1.5);
  line("ch6", "#f59e0b", 1.5);
  line("ch3", "#22d3ee", 2.25);
}

/* ------------------------------------------------------------------ */
/* render                                                              */
/* ------------------------------------------------------------------ */
function signedPct(v) { const n = Math.round(v / 10); return (n > 0 ? "+" : "") + n + "%"; }

function render(now) {
  const isSim = UI.mode === "sim";
  const ch = isSim ? sim.ch : live.ch;
  const stName = isSim ? sim.stName : (live.state || null);
  const profile = isSim ? sim.profile : live.profile;
  const armStyle = isSim ? sim.armStyle : live.armStyle;

  /* ---- pads ---- */
  let lx, ly, rx, ry;
  if (isSim) { lx = stick.lx; ly = stick.ly; rx = stick.rx; ry = stick.ry; }
  else if (live.hasRaw) {
    lx = clamp(Math.round((live.raw[0] - 2048) / 2.048), -1000, 1000);
    ly = clamp(Math.round((live.raw[1] - 2048) / 2.048), -1000, 1000);
    rx = clamp(Math.round((live.raw[2] - 2048) / 2.048), -1000, 1000);
    ry = clamp(Math.round((live.raw[3] - 2048) / 2.048), -1000, 1000);
  } else {
    lx = clamp(Math.round((ch[3] - 1500) * 2), -1000, 1000);
    ly = clamp(Math.round((ch[2] - 1500) * 2), -1000, 1000);
    rx = clamp(Math.round((ch[0] - 1500) * 2), -1000, 1000);
    ry = clamp(Math.round((ch[1] - 1500) * 2), -1000, 1000);
  }
  const setDot = (id, x, y) => { const el = $(id); el.style.left = (50 + (x / 1000) * 45) + "%"; el.style.top = (50 - (y / 1000) * 45) + "%"; };
  setDot("#dotL", lx, ly); setDot("#dotR", rx, ry);
  $("#lx").textContent = signedPct(lx); $("#ly").textContent = signedPct(ly);
  $("#rxv").textContent = signedPct(rx); $("#ryv").textContent = signedPct(ry);
  $("#padL").classList.toggle("readonly", !isSim); $("#padR").classList.toggle("readonly", !isSim);
  $("#simHint").textContent = isSim
    ? "Simulator — drag the pads, click the switches. The TX auto-arms once on load; click SW2 to disarm, SW1 to change profile, then arm again."
    : (live.source === "RX" ? "Live · RX serial — read-only. Pads are derived from the PPM channels."
      : (live.via === "wifi" ? "Live · TX over Wi-Fi — read-only. Commands go to http://192.168.4.1." : "Live · TX serial — read-only. Move the real sticks."));

  /* ---- header chips ---- */
  const mb = $("#modeBadge");
  mb.textContent = isSim ? "Simulator" : (live.source === "RX" ? "Live · RX serial" : (live.via === "wifi" ? "Live · TX Wi-Fi" : "Live · TX serial"));
  mb.className = "chip " + (isSim ? "info" : "ok");
  const curState = stName || (ch[5] >= 1800 ? "ARMED" : "DISARMED");
  const sb = $("#stateBadge");
  sb.textContent = "TX: " + curState;
  sb.className = "chip " + (curState === "ARMED" ? "ok" : curState === "DISARMED" ? "" : "warn");

  /* ---- switches (sim interactive, live read-only) ---- */
  const sw1Closed = isSim ? sim.sw1Closed : (profile ? profile === "collective" : ch[4] >= 1750);
  const armOn = ch[5] >= 1800;
  const p1 = $("#pillSW1");
  p1.className = "swbtn " + (sw1Closed ? "on" : "off");
  p1.innerHTML = "SW1 · profile<small>" + (sw1Closed ? "closed → Collective / Stabilize (CH5 2000)" : "open → Loiter (CH5 1500)") + "</small>";
  p1.disabled = !isSim;
  const p2 = $("#pillSW2");
  p2.className = "swbtn " + (curState !== "DISARMED" ? "on" : "off");
  p2.innerHTML = "SW2 · arm<small>" + (curState === "ARMED" ? "ARMED — click to disarm"
    : curState === "DISARMED" ? "disarmed — click to arm" : curState + " …") + "</small>";
  p2.disabled = !isSim;
  $("#cscBtn").disabled = !isSim;

  /* ---- TX power select ---- */
  const txpSel = $("#txpSel");
  txpSel.disabled = !(UI.mode === "live" && live.source === "TX");
  if (UI.mode === "live" && live.txp !== null) {
    const want = live.txp.toFixed(1);
    if (Array.from(txpSel.options).some(o => o.value === want)) txpSel.value = want;
  } else if (isSim) txpSel.value = "8.5";

  /* ---- invert buttons ---- */
  const invNow = isSim ? sim.inv : live.inv;
  const invEditable = isSim || (UI.mode === "live" && live.source === "TX");
  invBtns.forEach((b, i) => {
    b.classList.toggle("on", !!invNow[i]);
    b.disabled = !invEditable;
    b.title = "Invert " + AXIS_LBL[i] + (invNow[i] ? " (currently inverted)" : "");
  });

  /* ---- stick map selects ---- */
  const fmNow = isSim ? sim.fmap : live.fmap;
  const fmEditable = isSim || (UI.mode === "live" && live.source === "TX");
  fmSels.forEach((sel, i) => { sel.value = fmNow[i]; sel.disabled = !fmEditable; });
  $("#mapHint").textContent = "now:  " + [0, 1, 2, 3].map(s => AXES[s] + " → " + FM_NAMES[fmNow.indexOf(s)]).join("   ·   ");

  /* ---- RX receives ---- */
  const rxNotes = [
    ch[0] >= 1750 ? "full right" : ch[0] <= 1250 ? "full left" : Math.abs(ch[0] - 1500) < 15 ? "centred" : "stick",
    ch[1] >= 1750 ? "full up" : ch[1] <= 1250 ? "full down" : Math.abs(ch[1] - 1500) < 15 ? "centred" : "stick",
    "",
    ch[3] >= 1750 ? "full right" : ch[3] <= 1250 ? "full left" : Math.abs(ch[3] - 1500) < 15 ? "centred" : "stick",
    ch[4] <= 1230 ? "→ FLTMODE1 · RTL (failsafe value)" : ch[4] < 1630 ? "→ FLTMODE4 · Loiter" : "→ FLTMODE6 · Stabilize",
    ch[5] >= 1800 ? "→ Arm/Disarm switch HIGH (armed)" : "→ Arm/Disarm switch LOW (disarmed)"
  ];
  if (armStyle === "rudder") rxNotes[5] = "not used in arm:rudder (stays 1000 so failsafe does not disarm)";
  let hotIdx = -1;
  if (isSim) {
    if (sim.state === ST.ARMED_LIVE) { rxNotes[2] = profile === "collective" ? "collective · centre holds, stick up/down slews 400 µs/s" : "loiter · centre 1500 = hold altitude"; hotIdx = 2; }
    else { rxNotes[2] = "forced 1000 — throttle-low arming gate"; hotIdx = 2; }
    if (sim.state === ST.ARMED_WAIT) { rxNotes[0] = rxNotes[1] = rxNotes[3] = "masked 1500 until sticks centre"; hotIdx = 0; }
    if (sim.state === ST.RUDDER_ARM) { rxNotes[3] = "yaw right — TX sends the arm stick command"; hotIdx = 3; }
    if (sim.state === ST.RUDDER_DISARM) { rxNotes[3] = "yaw left — TX sends the disarm stick command"; hotIdx = 3; }
  } else if (live.source === "RX" && live.link === "LOST") {
    for (let i = 0; i < 6; i++) rxNotes[i] = "failsafe value (no packet for 300 ms)";
    hotIdx = 4;
  }
  for (let i = 0; i < 6; i++) {
    const v = ch[i];
    const mk = $("#rxMk_" + i);
    mk.style.left = clamp((v - 1000) / 1000 * 100, 0, 100) + "%";
    mk.style.background = i === 3 ? "var(--cyan)" : i === 4 ? "var(--purple)" : i === 5 ? "var(--warn)" : "#60a5fa";
    mk.style.color = mk.style.background;
    $("#rxV_" + i).textContent = v;
    const n = $("#rxN_" + i);
    n.textContent = rxNotes[i];
    n.className = "note" + (i === hotIdx ? " hot" : "");
  }

  /* ---- FC view ---- */
  const failsafeRX = !isSim && live.source === "RX" && live.link === "LOST";
  const mode = fcModeFromCh5(ch[4]);
  const modeBox = $("#modeBox");
  modeBox.className = "modebox " + (failsafeRX ? "fs" : mode.cls);
  $("#fcMode").textContent = failsafeRX ? "FS · " + mode.name : mode.name;
  $("#fcModeNote").textContent = failsafeRX ? "RX link LOST → failsafe values → CH5 = 1000 → FLTMODE1" : mode.note;

  const rudderLive = armStyle === "rudder" || (!isSim && live.armStyle === "rudder" && live.source === "TX");
  if (rudderLive) $("#fcArm").textContent = "not used (arm:rudder) — CH6 " + ch[5];
  else $("#fcArm").textContent = ch[5] >= 1800 ? "HIGH → armed" : "LOW → disarmed";

  const thrPct = Math.round((ch[2] - 1000) / 10);
  let thrTxt;
  if (mode.name === "Loiter") {
    const d = ch[2] - 1500;
    thrTxt = ch[2] + " (" + (Math.abs(d) < 30 ? "centre → hold altitude" : d > 0 ? "climb " + (Math.round(d / 500 * 25) / 10) + " m/s" : "descend " + (Math.round(-d / 500 * 25) / 10) + " m/s") + " · " + thrPct + "% thrust)";
  } else if (mode.name === "Stabilize") {
    thrTxt = ch[2] + " (" + (ch[2] <= 1010 ? "idle 0%" : thrPct + "% thrust") + ")";
  } else thrTxt = ch[2] + " (" + thrPct + "%)";
  $("#fcThr").textContent = thrTxt;

  if (isSim) $("#fcLink").textContent = "simulated ESP-NOW link · 100 Hz";
  else if (live.source === "RX") $("#fcLink").textContent = live.link === "LOST" ? "RX reports LOST (failsafe)" : "RX good=" + live.good + " bad=" + live.bad;
  else if (live.source === "TX") $("#fcLink").textContent = "TX serial (RX link not observed)";
  else $("#fcLink").textContent = "—";
  $("#fcLink").style.color = failsafeRX ? "var(--bad)" : "";

  $("#fcState").textContent = isSim
    ? sim.stName + " · " + sim.profile + " · arm:" + sim.armStyle
    : (live.state ? live.state + (live.profile ? " · " + live.profile : "") + (live.armStyle ? " · arm:" + live.armStyle : "") : (live.source ? "(classic TX log — no state field)" : "—"));

  let explain = "";
  if (failsafeRX) explain = "Link lost for >300 ms → the ESP8266 RX outputs its failsafe values (1500,1500,1500,1500,1000,1000). CH5 = 1000 selects FLTMODE1 (set it to RTL). With arm:switch, CH6 = 1000 also disarms.";
  else if (mode.name === "Stabilize" && profile !== "loiter") explain = "Collective profile with the FC in Stabilize: CH3 is idle (1000) until armed; then centre holds the throttle and pushing the stick up/down slews it at 400 µs/s. It holds throttle, not altitude — trim the hover point with the stick.";
  else if (mode.name === "Loiter") explain = "Loiter profile: CH3 centre = 1500 → the FC holds altitude. Push above 1500 to climb, below to descend, release to hold. While disarmed CH3 is forced to 1000 so the FC's throttle-low arming check passes.";
  else if (mode.name === "RTL") explain = "FLTMODE1 — this is what the receiver emits during failsafe. Set FLTMODE1 = RTL (6) on the FC.";
  else explain = "CH5 is between programmed values — set FLTMODE4 = Loiter (5), FLTMODE6 = Stabilize (0), FLTMODE1 = RTL (6).";
  $("#fcExplain").textContent = explain;

  /* ---- context tip ---- */
  const tip = $("#tip"), tipText = $("#tipText");
  let tipCls = "tip", txt;
  if (isSim) {
    if (sim.state === ST.DISARMED) txt = "Disarmed. CH3 is forced to 1000. Click SW2 — or press ▶ CSC arm gesture — to arm.";
    else if (sim.state === ST.ARMED_WAIT) txt = "Armed, waiting for the sticks to centre: roll/pitch/yaw are masked to 1500 and CH3 is 1000 so the FC's pre-arm checks pass.";
    else if (sim.state === ST.RUDDER_ARM) { txt = "Rudder arm pulse: the TX is sending throttle 1000 + full yaw right for 2 s — the FC arms itself."; tipCls = "tip warn"; }
    else if (sim.state === ST.RUDDER_DISARM) { txt = "Rudder disarm pulse: throttle 1000 + full yaw left for 2 s."; tipCls = "tip warn"; }
    else if (sim.profile === "loiter") { txt = "Armed · Loiter. The throttle axis (" + AXES[fmNow[2]] + ") centred = hold altitude · + climbs · − descends. Release and the FC holds."; tipCls = "tip ok"; }
    else { txt = "Armed · Collective (Stabilize). Centre holds the throttle; push the throttle axis (" + AXES[fmNow[2]] + ") + to raise throttle, − to lower; release to hold it."; tipCls = "tip ok"; }
  } else if (!live.source) txt = "Connected — waiting for data… (pick the TX usbmodem port or the RX usb-serial port)";
  else if (failsafeRX) { txt = "Receiver failsafe: no packets for 300 ms → the RX outputs 1500,1500,1500,1500,1000,1000 → CH5 = 1000 → FLTMODE1 (RTL)."; tipCls = "tip warn"; }
  else if (live.source === "RX") txt = live.link === "OK" ? "Live RX output — link OK, packet counts good=" + live.good + " bad=" + live.bad + "." : "Live RX output.";
  else if (curState === "WAIT_CENTRE") txt = "Armed, waiting for the sticks to centre: sticks masked to 1500, CH3 = 1000.";
  else if (curState === "ARMED" && profile === "collective") { txt = "Armed · collective: centre holds; push the throttle axis (" + AXES[fmNow[2]] + ") + / − to slew CH3."; tipCls = "tip ok"; }
  else if (curState === "ARMED") { txt = "Armed · Loiter: CH3 centre 1500 = hold altitude (throttle axis " + AXES[fmNow[2]] + ")."; tipCls = "tip ok"; }
  else txt = "TX disarmed: CH3 forced to 1000. Press SW2 on the TX (or do the CSC gesture) to arm.";
  tip.className = tipCls; tipText.textContent = txt;

  /* ---- packet ---- */
  const pkt = rcPacket(ch);
  $("#pktHex").textContent = hex(pkt);
  const crc = new DataView(pkt.buffer).getUint16(16, true);
  $("#pktCrc").innerHTML = 'CRC <b class="mono">0x' + crc.toString(16).toUpperCase().padStart(4, "0") + "</b> " +
    (crc === crc16(pkt, 16) ? "<span style='color:var(--ok)'>✓ valid</span>" : "<span style='color:var(--bad)'>✗ invalid</span>") +
    " · " + (ch[2] <= 1010 && ch[5] <= 1010 ? "disarmed / throttle-low frame" : "armed frame");

  pushSample(now, ch, curState);
  renderCalibrate();
}

/* ------------------------------------------------------------------ */
/* calibration UI                                                      */
/* ------------------------------------------------------------------ */
function canCalibrate() { return UI.mode === "live" && live.source === "TX"; }
function fmtArr(a) { return "[" + a.join(", ") + "]"; }
function setTd(id, txt, cls) { const el = $(id); if (!el) return; el.textContent = txt; el.className = cls || ""; }

function renderCalibrate() {
  const ok = canCalibrate();
  const notice = $("#calNotice"), ntxt = $("#calNoticeText");
  if (ok) {
    notice.className = "callout ok";
    ntxt.innerHTML = "Connected to the <b>TX</b>" + (live.state ? " — " + live.state + (live.profile ? " · " + live.profile : "") : "") + ". Calibrate with the sticks on the bench, props off.";
  } else if (UI.mode === "live" && live.source === "RX") {
    notice.className = "callout warn";
    ntxt.innerHTML = "You're connected to the <b>RX</b>. Calibration needs the TX (C3 usbmodem port running <b>c3_tx_dji</b>).";
  } else if (UI.mode === "sim") {
    notice.className = "callout";
    ntxt.innerHTML = "You're in the <b>simulator</b>. Calibration talks to the real transmitter — connect the C3 SuperMini (usbmodem port, <b>c3_tx_dji</b>).";
  } else {
    notice.className = "callout";
    ntxt.innerHTML = "Connected — waiting for TX data…";
  }
  $("#calConnectBtn").classList.toggle("hidden", ok);
  $("#calConnectBtn").disabled = !("serial" in navigator);
  $("#calWarn").classList.toggle("hidden", !live.calOld);
  const hasReply = !!live.lastReply && (live.calOld || live.lastReply.indexOf("cal:") === 0 || live.lastReply.indexOf("inv") === 0);
  $("#calReply").classList.toggle("hidden", !hasReply);
  if (hasReply) $("#calReplyText").textContent = "TX replied: " + live.lastReply;

  /* disabled states */
  const busy = cal.capturing;
  $("#calCentreBtn").disabled = !ok || busy;
  $("#calRefreshBtn").disabled = !ok;
  $("#calFarBtn").disabled = !ok || busy;
  $("#calDoneBtn").disabled = !ok || !busy;
  $("#calAbortBtn").disabled = !ok || !busy;
  $("#calResetBtn").disabled = !ok || busy;

  /* stored calibration rows */
  $("#calSourceChip").textContent = live.calFromDevice ? "from TX" : "defaults";
  $("#calSourceChip").className = "chip " + (live.calFromDevice ? "ok" : "");
  $("#calSourceChip").style.fontWeight = "500";
  for (let i = 0; i < 4; i++) {
    setTd("calS_c_" + i, live.cal.c[i], "ok");
    setTd("calS_pos_" + i, live.cal.pos[i], "ok");
    setTd("calS_neg_" + i, live.cal.neg[i], "ok");
  }

  /* step 1 rows: raw ADC now vs stored centre */
  for (let i = 0; i < 4; i++) {
    const raw = live.hasRaw ? live.raw[i] : null;
    const ctr = live.cal.c[i];
    setTd("calC_raw_" + i, raw === null ? "—" : raw, raw === null ? "dim" : "ok");
    setTd("calC_ctr_" + i, ctr, "ok");
    if (raw === null) setTd("calC_off_" + i, "—", "dim");
    else { const off = raw - ctr; setTd("calC_off_" + i, (off > 0 ? "+" : "") + off, Math.abs(off) <= 15 ? "ok" : "warn"); }
  }

  /* step 2 rows */
  const now = performance.now();
  let left = 0;
  if (cal.capturing) {
    const remainMs = (cal.leftMs !== null && cal.leftMs !== undefined) ? cal.leftMs : (FW.CAL_CAPTURE_MS - (now - cal.startedAt));
    left = Math.max(0, Math.ceil(remainMs / 1000));
    $("#calCountdown").textContent = "capturing… " + left + " s left";
  } else $("#calCountdown").textContent = "";
  for (let i = 0; i < 4; i++) {
    if (cal.capturing) {
      const mn = cal.min[i], mx = cal.max[i];
      const moved = mx > mn && mn < 4095;
      const c = live.cal.c[i];
      const pos = moved ? mx - c : null;
      const neg = moved ? c - mn : null;
      setTd("calF_min_" + i, moved ? mn : "—", moved ? "ok" : "dim");
      setTd("calF_max_" + i, moved ? mx : "—", moved ? "ok" : "dim");
      setTd("calF_pos_" + i, pos === null ? "—" : (pos > 0 ? pos : 0), pos !== null && pos >= FW.CAL_MIN_SPAN ? "ok" : "warn");
      setTd("calF_neg_" + i, neg === null ? "—" : (neg > 0 ? neg : 0), neg !== null && neg >= FW.CAL_MIN_SPAN ? "ok" : "warn");
      const good = pos !== null && pos >= FW.CAL_MIN_SPAN && neg >= FW.CAL_MIN_SPAN;
      setTd("calF_ok_" + i, good ? "✓" : "move", good ? "ok" : "warn");
    } else {
      setTd("calF_min_" + i, "—", "dim"); setTd("calF_max_" + i, "—", "dim");
      setTd("calF_pos_" + i, live.cal.pos[i], "dim"); setTd("calF_neg_" + i, live.cal.neg[i], "dim");
      setTd("calF_ok_" + i, "·", "dim");
    }
  }
}

async function sendSerial(str) {
  if (UI.mode === "live" && live.via === "wifi") {
    try {
      const r = await fetch(live.wifiBase + "/api/cmd?c=" + encodeURIComponent(str), { cache: "no-store" });
      if (!r.ok) throw new Error("HTTP " + r.status);
      log("→ " + str + "  (Wi-Fi)");
      await pollWifiOnce();
      return true;
    } catch (e) { log("send error: " + e.message); return false; }
  }
  if (!port || !port.writable) { log("not connected — can't send '" + str + "'"); return false; }
  try {
    const w = port.writable.getWriter();
    await w.write(new TextEncoder().encode(str + "\n"));
    w.releaseLock();
    log("→ " + str);
    return true;
  } catch (e) { log("send error: " + e.message); return false; }
}

/* ------------------------------------------------------------------ */
/* Wi-Fi link to the TX's own access point (http://192.168.4.1)        */
/* ------------------------------------------------------------------ */
function applyStatus(j) {
  if (!j || !j.ok) return false;
  UI.mode = "live"; live.via = "wifi"; live.source = "TX"; live.link = null;
  live.state = j.state; live.profile = j.profile; live.armStyle = j.arm;
  if (Array.isArray(j.ch)) live.ch = j.ch;
  if (Array.isArray(j.raw)) { live.raw = j.raw; live.hasRaw = true; }
  if (Array.isArray(j.mv)) live.mv = j.mv;
  if (j.cal) { live.cal = j.cal; live.calFromDevice = true; }
  if (Array.isArray(j.inv)) { live.inv = j.inv; live.invFromDevice = true; }
  if (Array.isArray(j.axis)) { live.fmap = j.axis; live.fmapFromDevice = true; }
  if (typeof j.txp === "number") live.txp = j.txp;
  live.good = j.oktx | 0; live.bad = j.failtx | 0;
  cal.capturing = !!j.capture;
  if (cal.capturing) { cal.min = j.capmin; cal.max = j.capmax; cal.leftMs = j.capms; }
  else cal.leftMs = null;
  live.calOld = false;
  return true;
}
async function pollWifiOnce() {
  const r = await fetch(live.wifiBase + "/api/status", { cache: "no-store" });
  if (!r.ok) throw new Error("HTTP " + r.status);
  return applyStatus(await r.json());
}
async function wifiLoop() {
  if (!(UI.mode === "live" && live.via === "wifi")) return;
  try { await pollWifiOnce(); } catch (e) { /* keep last values */ }
  if (UI.mode === "live" && live.via === "wifi") wifiTimer = setTimeout(wifiLoop, 200);
}
let wifiTimer = null;
function wifiStop() { if (wifiTimer) { clearTimeout(wifiTimer); wifiTimer = null; } }
async function connectWifi(host) {
  const base = (host !== undefined) ? host : ((location.hostname === "192.168.4.1") ? "" : "http://192.168.4.1");
  const prev = live.wifiBase;
  live.wifiBase = base;
  try {
    await pollWifiOnce();
    wifiStop();
    $("#dot").classList.add("live"); $("#dot").classList.remove("sim");
    $("#connect").disabled = true; $("#disconnect").disabled = false;
    log("Wi-Fi: connected to TX at " + (base || location.origin));
    wifiLoop();
  } catch (e) {
    live.wifiBase = prev;
    log("Wi-Fi connect failed (" + e.message + "). Join Wi-Fi “BLIP-TX” (password blip1234) and open http://192.168.4.1 — or use Connect TX/RX over USB.");
  }
}

$("#calConnectBtn").addEventListener("click", connect);
$("#calCentreBtn").addEventListener("click", async () => {
  if (!canCalibrate()) return;
  if (await sendSerial("cal:c")) setTimeout(() => sendSerial("cal?"), 400);
});
$("#calRefreshBtn").addEventListener("click", () => { if (canCalibrate()) sendSerial("cal?"); });
$("#calFarBtn").addEventListener("click", async () => {
  if (!canCalibrate() || cal.capturing) return;
  cal.min = [4095, 4095, 4095, 4095]; cal.max = [0, 0, 0, 0];
  cal.startedAt = performance.now();
  cal.leftMs = null;
  cal.capturing = true;
  await sendSerial("cal:f");
});
$("#calDoneBtn").addEventListener("click", async () => { if (canCalibrate() && cal.capturing) await sendSerial("cal:done"); });
$("#calAbortBtn").addEventListener("click", async () => { if (canCalibrate() && cal.capturing) await sendSerial("cal:abort"); });
$("#calResetBtn").addEventListener("click", async () => {
  if (!canCalibrate()) return;
  if (await sendSerial("cal:reset")) setTimeout(() => sendSerial("cal?"), 500);
});

/* ------------------------------------------------------------------ */
/* main loop                                                           */
/* ------------------------------------------------------------------ */
let lastFrame = performance.now();
function frame(ts) {
  const dt = clamp(ts - lastFrame, 0, 100);
  lastFrame = ts;
  if (UI.mode === "sim") {
    if (sim.demo) {
      if (ts < sim.demo.until) { stick.lx = sim.demo.v[0]; stick.ly = sim.demo.v[1]; stick.rx = sim.demo.v[2]; stick.ry = sim.demo.v[3]; }
      else { sim.demo = null; stick.lx = stick.ly = stick.rx = stick.ry = 0; }
    }
    sim.axis = [stick.lx, stick.ly, stick.rx, stick.ry].map((v, i) => sim.inv[i] ? -v : v);
    sim.f = [sim.axis[sim.fmap[0]], sim.axis[sim.fmap[1]], sim.axis[sim.fmap[2]], sim.axis[sim.fmap[3]]];
    if (sim.autoArm && sim.state === ST.DISARMED && !sim.cscActive && !sim.demo && ts - sim.lastAutoArm > 900) {
      const still = Math.abs(stick.lx) < 50 && Math.abs(stick.ly) < 50 && Math.abs(stick.rx) < 50 && Math.abs(stick.ry) < 50;
      if (still) { sim.lastAutoArm = ts; simPressSW2(); }
    }
    simStep(ts, dt);
  } else if (cal.capturing) {
    /* safety: stop the web capture if the TX stops talking */
    if (performance.now() - cal.startedAt > FW.CAL_CAPTURE_MS + 3000) { cal.capturing = false; }
  }
  render(ts);
  drawGraph(ts);
  requestAnimationFrame(frame);
}
requestAnimationFrame(frame);

/* ------------------------------------------------------------------ */
/* Web Serial                                                          */
/* ------------------------------------------------------------------ */
let port = null, reader = null, keep = false;

function parseTxLine(t) {
  const re = /(J\d\.\w)=(\d+)\/(\d+)mV/g; let m, got = false;
  while ((m = re.exec(t))) {
    const idx = AXES.indexOf(m[1]);
    if (idx >= 0) { live.raw[idx] = +m[2]; live.mv[idx] = +m[3]; }
    got = true;
  }
  live.hasRaw = got;
  if (got && cal.capturing) {
    for (let i = 0; i < 4; i++) {
      if (live.raw[i] < cal.min[i]) cal.min[i] = live.raw[i];
      if (live.raw[i] > cal.max[i]) cal.max[i] = live.raw[i];
    }
  }
  const cm = t.match(/ch:\s*(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)/);
  if (cm) for (let i = 0; i < 6; i++) live.ch[i] = +cm[i + 1];
  const sm = t.match(/state=(\w+)/), pm = t.match(/profile=(\w+)/), am = t.match(/arm=(\w+)/);
  if (sm) live.state = sm[1];
  if (pm) live.profile = pm[1];
  if (am) live.armStyle = am[1];
  if (!sm) {
    live.state = live.ch[5] >= 1800 ? "ARMED" : "DISARMED";
    live.profile = live.ch[4] >= 1750 ? "collective" : "loiter";
    live.armStyle = null;
  }
  live.source = "TX"; live.link = null;
  if (!live.synced) {
    live.synced = true;
    setTimeout(() => { sendSerial("cal?"); sendSerial("inv?"); sendSerial("txp?"); sendSerial("axis?"); }, 200);
  }
}
function parseRxLine(t) {
  const gm = t.match(/good=(\d+)\s+bad=(\d+)/);
  if (gm) { live.good = +gm[1]; live.bad = +gm[2]; }
  const lm = t.match(/link=(\w+)/); if (lm) live.link = lm[1];
  const cm = t.match(/ch:\s*(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)/);
  if (cm) for (let i = 0; i < 6; i++) live.ch[i] = +cm[i + 1];
  live.source = "RX"; live.state = null; live.profile = null; live.armStyle = null; live.hasRaw = false;
}
function parseCalLine(t) {
  const parseList = (key) => {
    const m = t.match(new RegExp(key + "=(\\d+(?:,\\d+){3})"));
    return m ? m[1].split(",").map(Number) : null;
  };
  const c = parseList("c"), pos = parseList("pos"), neg = parseList("neg");
  if (!c || !pos || !neg) return false;
  live.cal = { c, pos, neg };
  live.calFromDevice = true;
  return true;
}
function parseInvLine(t) {
  const m = t.match(/^inv:\s*([01]),([01]),([01]),([01])/);
  if (!m) return false;
  live.inv = [+m[1], +m[2], +m[3], +m[4]];
  live.invFromDevice = true;
  return true;
}
function parseAxisLine(t) {
  const m = t.match(/^axis:\s*(\d),(\d),(\d),(\d)/);
  if (!m) return false;
  live.fmap = [+m[1], +m[2], +m[3], +m[4]];
  live.fmapFromDevice = true;
  return true;
}
function onSerialLine(t) {
  log(t);
  if (t.startsWith("raw:")) { parseTxLine(t); UI.mode = "live"; }
  else if (/^good=/.test(t)) { parseRxLine(t); UI.mode = "live"; }
  else if (t.startsWith("err:")) {
    live.lastReply = t;
    if (/unknown cmd/i.test(t)) live.calOld = true;
  }
  else if (t.startsWith("inv")) { live.lastReply = t; parseInvLine(t); }
  else if (t.startsWith("txp")) {
    live.lastReply = t;
    const m = t.match(/^txp:\s*([\d.]+)/);
    if (m) live.txp = parseFloat(m[1]);
  }
  else if (t.startsWith("axis")) { live.lastReply = t; parseAxisLine(t); }
  else if (t.startsWith("cal:")) {
    live.lastReply = t;
    if (t.indexOf("c=") >= 0 && parseCalLine(t)) { /* calibration summary */ }
    if (t.indexOf("far capture started") >= 0) {
      cal.capturing = true; cal.startedAt = performance.now(); cal.leftMs = null;
      cal.min = [4095, 4095, 4095, 4095]; cal.max = [0, 0, 0, 0];
    } else if (t.indexOf("far saved") >= 0 || t.indexOf("far capture aborted") >= 0) {
      cal.capturing = false;
    }
  }
}

async function connect() {
  if (!("serial" in navigator)) { log("Web Serial unsupported — use Chrome/Edge desktop."); return; }
  wifiStop();
  try {
    port = await navigator.serial.requestPort();
    await port.open({ baudRate: 115200 });
    $("#dot").classList.add("live"); $("#dot").classList.remove("sim");
    $("#connect").disabled = true; $("#disconnect").disabled = false;
    live.via = "serial";
    live.synced = false; live.lastReply = ""; live.calOld = false;
    log("Connected @115200 — waiting for lines…");
    keep = true; readLoop();
  } catch (e) { log("Connect error: " + e.message); }
}
async function disconnect() {
  keep = false;
  try { if (reader) await reader.cancel(); } catch (e) {}
  try { if (port) await port.close(); } catch (e) {}
  port = reader = null;
  wifiStop();
  $("#dot").classList.remove("live"); $("#dot").classList.add("sim");
  $("#connect").disabled = false; $("#disconnect").disabled = true;
  cal.capturing = false; cal.leftMs = null;
  UI.mode = "sim"; live.source = null; live.via = null;
  log("Disconnected — back to simulator.");
}
async function readLoop() {
  const dec = new TextDecoderStream();
  port.readable.pipeTo(dec.writable).catch(() => {});
  reader = dec.readable.getReader();
  let buf = "";
  try {
    while (keep) {
      const { value, done } = await reader.read(); if (done) break;
      buf += value; let i;
      while ((i = buf.indexOf("\n")) >= 0) {
        const line = buf.slice(0, i).replace(/\r$/, ""); buf = buf.slice(i + 1);
        const t = line.trim(); if (!t) continue;
        onSerialLine(t);
      }
    }
  } catch (e) { if (keep) log("read error: " + e.message); }
  finally { try { reader.releaseLock(); } catch (e) {} }
}
$("#connect").onclick = connect;
$("#connectWifi").onclick = () => connectWifi();
$("#disconnect").onclick = disconnect;
$("#toSim").onclick = () => { if (UI.mode !== "sim") { log("Switched to simulator (serial stays connected)."); UI.mode = "sim"; live.via = null; wifiStop(); } };
$("#dot").classList.add("sim");

/* served from the TX access point? connect automatically */
if (location.hostname === "192.168.4.1") {
  log("Served by the TX access point — connecting over Wi-Fi…");
  connectWifi("");
} else {
  log("Simulator running. USB: Connect TX/RX (usbmodem… C3). Wi-Fi: join “BLIP-TX” (password blip1234), then click Wi-Fi TX or open http://192.168.4.1");
}
</script>
</body>
</html>
)BLIPHTML";
