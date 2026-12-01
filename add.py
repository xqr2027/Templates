import subprocess
import sys
import json
import os
from datetime import datetime

LOG_FILE = "upload_log.json"

def load_log():
    if os.path.exists(LOG_FILE):
        with open(LOG_FILE, 'r', encoding='utf-8') as f:
            return json.load(f)
    return []

def save_log(log_data):
    with open(LOG_FILE, 'w', encoding='utf-8') as f:
        json.dump(log_data, f, ensure_ascii=False, indent=4)

def main():
    # 🌟 第一步：先拉取最新代码！确保日志和编号是最新的
    print("正在同步远程仓库 (pull)...")
    # 注意：如果本地有未提交的修改，pull 可能会失败。
    # 但因为我们还没 add，所以只要工作区干净就能 pull 成功。
    pull_res = subprocess.run(["git", "pull", "--rebase", "origin", "main"], 
                              capture_output=True, text=True, encoding='utf-8', errors='ignore')
    if pull_res.returncode != 0:
        print("❌ 拉取远程代码失败，请检查网络或手动解决冲突。")
        print(pull_res.stderr)
        sys.exit(1)

    name = input("file name: ").strip()
    if not name:
        print("❌ 文件名不能为空！")
        sys.exit(1)

    if input(f"是否将 {name} 更新至仓库？(Y/N): ").upper() != 'Y':
        print("取消成功")
        sys.exit(0)

    status_result = subprocess.run(["git", "status", "--porcelain"], 
                                   capture_output=True, text=True, encoding='utf-8', errors='ignore')
    
    if not status_result.stdout.strip():
        print(f"\n⚠️ 警告：工作区是干净的，没有检测到任何新文件或修改！")
        sys.exit(0)

    # 🌟 第二步：此时读取日志，编号绝对是最新的
    log_data = load_log()
    next_id = max((item['id'] for item in log_data), default=0) + 1
    timestamp = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
    
    commit_msg = f"增加 {name} [#{next_id:03d}] [{timestamp}]"
    print(f"\n📝 准备提交: {commit_msg}")
    
    print("正在执行 git add...")
    subprocess.run(["git", "add", "."], check=True)

    print(f"正在提交...")
    subprocess.run(["git", "commit", "-m", commit_msg], check=True)

    print("正在推送到 GitHub (push)...")
    subprocess.run(["git", "push"], check=True)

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