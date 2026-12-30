@echo off
setlocal
cd /d "%~dp0..\.."
cmake -S . -B build -G Ninja -DCMAKE_CXX_COMPILER=g++ -DCMAKE_BUILD_TYPE=Release || exit /b 1
cmake --build build --target jet || exit /b 1
build\jet.exe | ffmpeg -y -v error -f rawvideo -pix_fmt rgb24 -s 720x1280 -framerate 30 -i - -c:v libx264 -preset veryfast -crf 15 -pix_fmt yuv420p output\jet\picture.mp4 || exit /b 1
python film\jet\audio.py || exit /b 1
ffmpeg -v error -y -i output\jet\picture.mp4 -i output\jet\mix.wav -c:v copy -c:a aac -b:a 160k -movflags +faststart "output\The Missed Boat - Animatic.mp4"
