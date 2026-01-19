const express = require("express");
const http = require("http");
const fs = require("fs");
const WebSocket = require("ws");
const { SerialPort } = require("serialport");
const { ReadlineParser } = require("@serialport/parser-readline");

// ===== SERIAL SETUP =====
const port = new SerialPort({
  path: "COM4",      // 🔴 CHANGE THIS TO YOUR ESP-01 PORT
  baudRate: 9600,
});

const parser = port.pipe(new ReadlineParser({ delimiter: "\n" }));

// ===== WEBSERVER =====
const app = express();
const server = http.createServer(app);
let prevString = "";
let currentData = "";
const wss = new WebSocket.Server({ server });

app.use(express.static("public"));

wss.on("connection", (ws) => {
  console.log("Web client connected");
});
let t = new Date().getTime();
// ===== WHEN SERIAL DATA COMES =====
parser.on("data", (data) => {
  data = data.trim();
  let da = data.split(",");
    console.log("frV : "+Number(da[0])+", "+"flV : "+Number(da[1])+", "+"brV : "+Number(da[2])+", "+"blV : "+Number(da[3])+", "+"pitch : "+Number(da[4])+"roll : "+Number(da[5])+", "+"pitchCor : "+Number(da[6]))+", "+"rollCorr : "+Number(da[7])+", "+"wx : "+Number(da[8])+", "+"wy : "+Number(da[9]);
    currentData = ((new Date().getTime())-t)+","+Number(da[0])+","+Number(da[1])+","+Number(da[2])+","+Number(da[3])+","+Number(da[4])+","+Number(da[5])+","+Number(da[6]) +","+Number(da[7]) +","+Number(da[8]) + ",\n";
    fs.appendFile('flightLogs.txt', currentData, err => {
      if (err) {
        // console.error('Error appending to file:', err);
      } else {
        // console.log('Content appended successfully!');
      }
    });


  // Forward telemetry to web clients
  wss.clients.forEach((client) => {
    if (client.readyState === WebSocket.OPEN) {
      client.send(data);
    }
  });
});

// ===== START SERVER =====
server.listen(3000, () => {
  console.log("✅ Server running at: http://localhost:3000");
});
