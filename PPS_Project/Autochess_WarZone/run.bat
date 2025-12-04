@echo off
echo Installing node modules if missing...
if not exist node_modules (
  npm init -y
  npm i express socket.io
)
echo Starting server...
node server.js
pause
