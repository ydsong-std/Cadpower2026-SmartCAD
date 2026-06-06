@echo off
setlocal
:: UTF-8 코드 페이지로 변경하여 한글 깨짐 방지
chcp 65001 > nul

:: -----------------------------------------------------------------
:: 설정: 원본 폴더와 기본 대상 폴더를 지정합니다.
:: 이 스크립트는 '\SetupPrj' 폴더에 위치해야 합니다.
:: -----------------------------------------------------------------
SET SOURCE_DIR=".\- Bin\x64_Release_R22"
SET DEST_BASE_DIR=".\x64"

ECHO.
ECHO ======================================================
ECHO           빌드 파일 배포를 시작합니다.
ECHO ======================================================
ECHO.
ECHO  * 원본 경로: %SOURCE_DIR%
ECHO.

:: -----------------------------------------------------------------
:: 1. \SetupPrj\x64\App1
:: -----------------------------------------------------------------
ECHO [1/8] App1 폴더로 복사 중...
copy /Y %SOURCE_DIR%\"CadPower 2026 SmartCAD.exe" %DEST_BASE_DIR%\"App1\"

:: -----------------------------------------------------------------
:: 2. \SetupPrj\x64\App1\Common
:: -----------------------------------------------------------------
ECHO [2/8] App1\Common 폴더로 복사 중...
copy /Y %SOURCE_DIR%\"CpRegInfo.dll"  %DEST_BASE_DIR%\"App1\Common\"
copy /Y %SOURCE_DIR%\"CpResource.dll" %DEST_BASE_DIR%\"App1\Common\"

:: -----------------------------------------------------------------
:: 3. \SetupPrj\x64\App1 DataLocation\R25
:: -----------------------------------------------------------------
ECHO [3/8] App1 DataLocation\2026 폴더로 *.irx 파일 복사 중...
copy /Y %SOURCE_DIR%\"*.irx" %DEST_BASE_DIR%\"App1 DataLocation\2026\"

:: -----------------------------------------------------------------
:: 4. \SetupPrj\x64\App1 DataLocation\Common
:: -----------------------------------------------------------------
ECHO [4/8] App1 DataLocation\Common 폴더로 복사 중...
copy /Y %SOURCE_DIR%\"CpRegInfo.dll" %DEST_BASE_DIR%\"App1 DataLocation\Common\"

:: -----------------------------------------------------------------
:: 5. \SetupPrj\x64\Files
:: -----------------------------------------------------------------
ECHO [5/8] Files 폴더로 복사 중...
copy /Y %SOURCE_DIR%\"CpRecover.exe"  %DEST_BASE_DIR%\"Files\"
copy /Y %SOURCE_DIR%\"CpRegister.exe" %DEST_BASE_DIR%\"Files\"
copy /Y %SOURCE_DIR%\"CpRename.exe"   %DEST_BASE_DIR%\"Files\"

:: -----------------------------------------------------------------
:: 6. \SetupPrj\x64\Files\Common
:: -----------------------------------------------------------------
ECHO [6/8] Files\Common 폴더로 복사 중...
copy /Y %SOURCE_DIR%\"ColorSelect.dll" %DEST_BASE_DIR%\"Files\Common\"
copy /Y %SOURCE_DIR%\"CpUserInfo.dll"  %DEST_BASE_DIR%\"Files\Common\"

:: -----------------------------------------------------------------
:: 7. \SetupPrj\x64\Files DataLocation
:: -----------------------------------------------------------------
ECHO [7/8] Files DataLocation 폴더로 복사 중...
copy /Y %SOURCE_DIR%\"LiveUpd.dl-" %DEST_BASE_DIR%\"Files DataLocation\"
copy /Y %SOURCE_DIR%\"LiveUpd.exe" %DEST_BASE_DIR%\"Files DataLocation\"

:: -----------------------------------------------------------------
:: 8. \SetupPrj\x64\Files DataLocation\Common
:: -----------------------------------------------------------------
ECHO [8/8] Files DataLocation\Common 폴더로 복사 중...
copy /Y %SOURCE_DIR%\"CpInfo.dll" %DEST_BASE_DIR%\"Files DataLocation\Common\"

ECHO.
ECHO ======================================================
ECHO           모든 파일 복사가 완료되었습니다.
ECHO ======================================================
ECHO.
pause
endlocal