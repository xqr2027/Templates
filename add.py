import subprocess
import sys
import json
import os
from datetime import datetime

# 本地日志文件名
LOG_FILE = "upload_log.json"

def load_log():
    """读取本地日志"""
    if os.path.exists(LOG_FILE):
        with open(LOG_FILE, 'r', encoding='utf-8') as f:
            return json.load(f)
    return []

def save_log(log_data):
    """保存日志到本地"""
    with open(LOG_FILE, 'w', encoding='utf-8') as f:
        json.dump(log_data, f, ensure_ascii=False, indent=4)

def main():
    name = input("file name: ").strip()
    if not name:
        print("❌ 文件名不能为空！")
        sys.exit(1)

    if input(f"是否将 {name} 更新至仓库？(Y/N): ").upper() != 'Y':
        print("取消成功")
        sys.exit(0)

    # 🌟 核心修复：强制使用 utf-8 编码读取 Git 输出，防止 Windows GBK 解码崩溃
    status_result = subprocess.run(
        ["git", "status", "--porcelain"], 
        capture_output=True, 
        text=True, 
        encoding='utf-8', 
        errors='ignore' # 忽略极少数无法解码的怪异字符
    )
    
    if not status_result.stdout.strip():
        print(f"\n⚠️ 警告：工作区是干净的，没有检测到任何新文件或修改！")
        print(f"请先将 '{name}' 相关的文件放入文件夹，然后再运行此脚本。\n")
        sys.exit(0)

    # 生成编号和时间戳
    log_data = load_log()
    next_id = max((item['id'] for item in log_data), default=0) + 1
    timestamp = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
    
    commit_msg = f"增加 {name} [#{next_id:03d}] [{timestamp}]"

    print(f"\n📝 准备提交: {commit_msg}")
    
    print("正在执行 git add...")
    subprocess.run(["git", "add", "."], check=True)

    print(f"正在提交...")
    subprocess.run(["git", "commit", "-m", commit_msg], check=True)

    print("正在同步远程仓库 (pull)...")
    subprocess.run(["git", "pull", "--rebase", "origin", "main"], check=True)

    print("正在推送到 GitHub (push)...")
    subprocess.run(["git", "push"], check=True)

    # 只有全部成功后，才写入本地日志
    log_data.append({
        "id": next_id,
        "timestamp": timestamp,
        "name": name,
        "commit_msg": commit_msg
    })
    save_log(log_data)

    print(f"\n✅ 成功！'{name}' 已更新至仓库。")
    print(f"📊 当前进度：第 {next_id} 次上传 | 时间：{timestamp}\n")

if __name__ == "__main__":
    main()