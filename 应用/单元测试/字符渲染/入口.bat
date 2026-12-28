chcp 65001
REM 切换UTF-8以支持终端显示中文。
cls
echo "[xdbg-入口]正在运行 %~f0"
cd ../../..

set "构建目标=xexe_uintTest_renderCharacter"
set "二进制文件结果=临时_构建\应用\单元测试\字符渲染\Release\单元测试_字符渲染.exe"

call 应用/运行工具/配置临时目录.bat

cmake -S . -B 临时_构建 -DPLOD2U_C_BUILD_TESTS=ON
cmake --build 临时_构建 --target %构建目标% --config Release --clean-first

echo ================ 运行 ================
%二进制文件结果%

exit /b
