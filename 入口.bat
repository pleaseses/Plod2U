chcp 65001
REM 切换UTF-8以支持终端显示中文。
cls
echo "[xdbg-入口]正在运行 %~f0"

set "构建目标=xexe_Plod2U"
set "二进制文件结果=临时_构建\应用\跋涉至你\Release\跋涉至你.exe"

if exist 临时_构建 rmdir /s /q 临时_构建
if exist build rmdir /s /q build

cmake -S . -B 临时_构建
cmake --build 临时_构建 --target %构建目标% --config Release --clean-first

echo ================ 运行 ================
%二进制文件结果%

REM 关闭 跋涉至你
exit /b
