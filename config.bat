echo -Copying dynamic libraries-

set "libPath=%~1"
set "outDir=%~2"

echo using projPath: "%libPath%"
echo and outDir: "%outDir%"

cd /d "%libPath%"

xcopy "*.dll" "%outDir%" /Y

echo -Libraries copied-