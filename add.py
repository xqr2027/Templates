import subprocess
import sys

name = input("file name: ").strip()
if input(f"是否将 {name} 更新至仓库？") != 'Y':
    print("取消成功")
    sys.exit(0)

print("正在执行 git add...")
# check=True 表示如果命令失败（比如没文件可提交），程序会直接报错停止，不会继续往下执行
subprocess.run(["git", "add", "."], check=True)

print(f"正在提交: 增加 {name}...")
# 直接把参数写成列表，完全不需要管单引号双引号！
subprocess.run(["git", "commit", "-m", f"增加 {name}"], check=True)

print("正在推送...")
subprocess.run(["git", "push"], check=True)

print("✅ 更新成功！")