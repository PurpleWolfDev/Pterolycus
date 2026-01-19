const ws = new WebSocket("ws://localhost:3000");

function colorFromThrottle(value) {
  value = Math.max(0, Math.min(100, value));
  const r = Math.floor((value / 100) * 255);
  const g = 255 - r;
  return `rgb(${r},${g},0)`;
}

ws.onmessage = (event) => {
  const data = event.data.split(",").map(Number);
  const [m1, m2, m3, m4, pitch, roll, pcorr, rcorr] = data;
  let fr = m1;
  let fl = m2;
  let br = m3;
  let bl = m4;
  // === MOTOR COLORS ===
  document.getElementById("fr").setAttribute("fill", colorFromThrottle(fr));
  document.getElementById("fl").setAttribute("fill", colorFromThrottle(fl));
  document.getElementById("br").setAttribute("fill", colorFromThrottle(br));
  document.getElementById("bl").setAttribute("fill", colorFromThrottle(bl));
  // === MOTOR % TEXT INSIDE CIRCLES ===
  document.getElementById("m1txt").textContent = `${((fl/100.0)*100).toFixed(0)}%`;
  document.getElementById("m2txt").textContent = `${((br/100.0)*100).toFixed(0)}%`;
  document.getElementById("m3txt").textContent = `${((fr/100.0)*100).toFixed(0)}%`;
  document.getElementById("m4txt").textContent = `${((bl/100.0)*100).toFixed(0)}%`;

  // === CENTER TELEMETRY ===
  document.getElementById("pitch").textContent = pitch.toFixed(2);
  document.getElementById("roll").textContent  = roll.toFixed(2);
  document.getElementById("pcorr").textContent = pcorr.toFixed(2);
  document.getElementById("rcorr").textContent = rcorr.toFixed(2);
};
