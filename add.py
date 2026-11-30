import subprocess
import sys

name = input("file name: ").strip()
if not name:
    print("❌ 文件名不能为空！")
    sys.exit(1)

if input(f"是否将 {name} 更新至仓库？(Y/N): ").upper() != 'Y':
    print("取消成功")
    sys.exit(0)

# 🌟 新增：自动检测工作区是否有文件变动
# 如果没有新文件或修改，git status --porcelain 会返回空字符串
status_result = subprocess.run(["git", "status", "--porcelain"], capture_output=True, text=True)
if not status_result.stdout.strip():
    print(f"\n⚠️ 警告：工作区是干净的，没有检测到任何新文件或修改！")
    print(f"请先将 '{name}' 相关的文件放入文件夹，然后再运行此脚本。\n")
    sys.exit(0)

print("\n正在执行 git add...")
subprocess.run(["git", "add", "."], check=True)

print(f"正在提交: 增加 {name}...")
subprocess.run(["git", "commit", "-m", f"增加 {name}"], check=True)

print("正在推送到 GitHub...")
subprocess.run(["git", "push"], check=True)

print(f"\n✅ 成功！'{name}' 已更新至仓库。\n")