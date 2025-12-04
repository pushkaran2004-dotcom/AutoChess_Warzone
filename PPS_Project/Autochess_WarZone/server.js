const express = require('express');
const http = require('http');
const { Server } = require('socket.io');
const { spawn } = require('child_process');
const path = require('path');

const app = express();
const server = http.createServer(app);
const io = new Server(server);

// Serve the website files from the 'public' folder
app.use(express.static('public'));

// --- LAUNCH THE C ENGINE ---
console.log("Attempting to launch ./AutoChess.exe...");
const engine = spawn('./AutoChess.exe');

engine.on('error', (err) => {
    console.error("CRITICAL ERROR: Failed to start engine. Is AutoChess.exe in this folder?", err);
});

// Setup Engine Communication
engine.stdin.setEncoding('utf-8');
engine.stdin.write("uci\n");     
engine.stdin.write("isready\n"); 

console.log("Engine Process Ready. Listening for UCI output.");

// --- LISTEN TO THE ENGINE OUTPUT (STDOUT) ---
let buffer = "";
engine.stdout.on('data', (data) => {
    buffer += data.toString();
    
    // Process output line by line
    const lines = buffer.split('\n');
    buffer = lines.pop(); // Keep incomplete lines in buffer

    for (const line of lines) {
        const trimmed = line.trim();
        
        // If the engine sends the best move, send it to the browser
        if (trimmed.startsWith('bestmove')) {
            const parts = trimmed.split(' ');
            const move = parts[1]; // e.g., "e2e4"
            console.log(`ENGINE -> BROWSER: ${move}`);
            io.emit('engineMove', move);
        }
    }
});

// --- LISTEN TO THE BROWSER (SOCKET INPUT) ---
io.on('connection', (socket) => {
    console.log('Web Browser Connected');

    socket.on('humanMove', (moveData) => {
        const { history } = moveData;
        console.log(`BROWSER -> ENGINE: position startpos moves ${history}`);

        // 1. Update Engine Board
        engine.stdin.write(`position startpos moves ${history}\n`);
        
        // 2. Tell Engine to Think (Updated to Depth 8)
        engine.stdin.write("go depth 8\n"); 
    });
});

// Start Web Server
server.listen(3000, () => {
    console.log('--- GUI IS ACTIVE ---');
    console.log('Open browser and go to: http://localhost:3000 (or http://autochess.local:3000)');
});