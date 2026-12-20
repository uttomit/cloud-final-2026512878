const { app, BrowserWindow } = require("electron");


function createWindow() {
 const win = new BrowserWindow({ width: 1000, height: 750 });
 win.loadFile("dashboard.html");
}


app.whenReady().then(() => {
 createWindow();
 // macOS: reopen a window when the dock icon is clicked
 app.on("activate", () => {
   if (BrowserWindow.getAllWindows().length === 0) createWindow();
 });
});


// Quit when all windows are closed (except on macOS)
app.on("window-all-closed", () => {
 if (process.platform !== "darwin") app.quit();
});
