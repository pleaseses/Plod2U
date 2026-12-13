chcp 65001
REM 切换UTF-8以支持终端显示中文。
cls
echo "[xdbg-入口]正在运行 %~f0"
cd ../../..

set "构建目标=xexe_imageCase_rayTracing_viewport"
set "二进制文件结果=临时_构建\应用\图像用例\光线追踪视口示意图\Release\图像用例_光线追踪视口示意图.exe"

if exist 临时_构建 rmdir /s /q 临时_构建
if exist build rmdir /s /q build

cmake -S . -B 临时_构建 -DPLOD2U_C_BUILD_TESTS=ON
cmake --build 临时_构建 --target %构建目标% --config Release --clean-first

echo ================ 运行 ================
%二进制文件结果%

exit /b
