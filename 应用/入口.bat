chcp 65001
REM 切换UTF-8以支持终端显示中文。
cls
echo "[xdbg-入口]正在运行 %~f0"
cd ..

set "二进制文件结果=临时_构建\应用\图像用例\渲染几何三角\Release\图像用例_渲染几何三角.exe"

if exist 临时_构建 rmdir /s /q 临时_构建
if exist 临时_测试结果 rmdir /s /q 临时_测试结果
mkdir 临时_测试结果
if exist build rmdir /s /q build
if exist out rmdir /s /q out

REM 关闭遥测
set DOTNET_COVERAGE_NOLOGO=1

cmake -S . -B 临时_构建 -DPLOD2U_C_BUILD_TESTS=ON -DPLOD2U_C_RUN_TESTS=ON
cmake --build 临时_构建 --config Debug

Microsoft.CodeCoverage.Console.exe collect --output 临时_测试结果/覆盖率.coverage ctest.exe --test-dir 临时_构建 -C Debug --output-on-failure

REM 关闭 图像用例
exit /b
