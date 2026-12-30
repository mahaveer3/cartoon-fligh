@echo off
setlocal
cd /d "%~dp0"
cmake -S . -B build -G Ninja -DCMAKE_CXX_COMPILER=g++ -DCMAKE_BUILD_TYPE=Release || exit /b 1
cmake --build build --target ball || exit /b 1
if not exist output mkdir output
build\ball.exe | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 1080x1920 -framerate 30 -i - -c:v libx264 -crf 15 -preset fast -pix_fmt yuv420p -movflags +faststart output\Ball.mp4 || exit /b 1
ffprobe -v error -count_frames -select_streams v:0 -show_entries stream=width,height,r_frame_rate,duration,nb_read_frames output\Ball.mp4
