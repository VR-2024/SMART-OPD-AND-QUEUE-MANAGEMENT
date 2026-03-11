# SmartOPD Terminal Launcher
# Hospital Queue Management System

Clear-Host
$Host.UI.RawUI.WindowTitle = "SmartOPD Terminal - Hospital Queue Management System"

Write-Host ""
Write-Host "╔══════════════════════════════════════════════════════════════╗" -ForegroundColor Green
Write-Host "║                    SMARTOPD TERMINAL                         ║" -ForegroundColor Green  
Write-Host "║              Hospital OPD Queue Management                   ║" -ForegroundColor Green
Write-Host "║                     Terminal Interface                       ║" -ForegroundColor Green
Write-Host "╚══════════════════════════════════════════════════════════════╝" -ForegroundColor Green
Write-Host ""
Write-Host "🏥 Welcome to SmartOPD Terminal Interface" -ForegroundColor Cyan
Write-Host ""
Write-Host "📋 Features:" -ForegroundColor Yellow
Write-Host "   • Patient Registration with Smart Priority" -ForegroundColor White
Write-Host "   • Real-time Queue Management" -ForegroundColor White  
Write-Host "   • Doctor Panel with Advanced Controls" -ForegroundColor White
Write-Host "   • Patient Status Tracking" -ForegroundColor White
Write-Host ""
Write-Host "🚀 Starting application..." -ForegroundColor Green
Write-Host ""

# Check if executable exists
if (Test-Path "OPD_System_v4.exe") {
    try {
        & ".\OPD_System_v4.exe"
    }
    catch {
        Write-Host "❌ Error running application: $($_.Exception.Message)" -ForegroundColor Red
    }
} else {
    Write-Host "❌ Error: OPD_System_v4.exe not found!" -ForegroundColor Red
    Write-Host ""
    Write-Host "💡 Please ensure the executable is in the same directory." -ForegroundColor Yellow
    Write-Host ""
}

Write-Host ""
Write-Host "👋 Thank you for using SmartOPD Terminal!" -ForegroundColor Cyan
Write-Host ""
Read-Host "Press Enter to exit"