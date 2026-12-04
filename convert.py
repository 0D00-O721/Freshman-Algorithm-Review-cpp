import os
import sys

# ================= 配置区域 =================
# ⚠️ 强烈建议：直接把你的代码文件夹拖进终端，或者右键属性复制完整路径，覆盖下面的路径
# 注意路径前面的 r 千万不要删，它能保证 Windows 路径里的反斜杠不报错
ROOT_DIR = r'D:\LargeFiles\01container\C++\基础算法\Basic Algorithm'

# 需要跳过的文件夹名（精确匹配）
SKIP_DIRS = {'.bin', '.out', '.git', '.vscode'}

# 需要处理的文件后缀
TARGET_EXTS = {'.cpp', '.h', '.hpp', '.c', '.cc', '.md'}
# ============================================

def is_utf8(filepath):
    """检测文件是否已经是合法的 UTF-8"""
    try:
        with open(filepath, 'r', encoding='utf-8') as f:
            f.read()
        return True
    except UnicodeDecodeError:
        return False

def convert_to_utf8():
    if not os.path.isdir(ROOT_DIR):
        print(f"❌ 找不到目录: {ROOT_DIR}")
        print("请检查脚本里的 ROOT_DIR 路径是否正确。")
        return

    total, converted, skipped, failed = 0, 0, 0, 0
    
    print(f"🚀 开始扫描目录: {ROOT_DIR}\n")

    for dirpath, dirnames, filenames in os.walk(ROOT_DIR):
        # 原地修改 dirnames，这样 os.walk 就不会进入这些被排除的文件夹
        dirnames[:] = [d for d in dirnames if d not in SKIP_DIRS]

        for file in filenames:
            ext = os.path.splitext(file)[1].lower()
            if ext not in TARGET_EXTS:
                continue

            total += 1
            filepath = os.path.join(dirpath, file)

            # 第一步：检查是否已经是 UTF-8
            if is_utf8(filepath):
                skipped += 1
                # print(f"⏭️ 已是 UTF-8，跳过: {file}") # 觉得吵可以注释掉这行
                continue

            # 第二步：尝试用 GB18030 读取并转为 UTF-8
            try:
                with open(filepath, 'r', encoding='gb18030') as f:
                    content = f.read()
                
                with open(filepath, 'w', encoding='utf-8') as f:
                    f.write(content)
                
                converted += 1
                print(f"✅ 转换成功: {file}")
            
            except UnicodeDecodeError:
                # 两种编码都解不开，说明文件可能是二进制或彻底损坏，安全起见不碰它
                failed += 1
                print(f"⚠️ 无法识别编码 (已安全跳过): {file}")
            except Exception as e:
                failed += 1
                print(f"❌ 发生错误 (已跳过): {file} -> {e}")

    print("\n" + "="*40)
    print("📊 转换结果统计:")
    print(f"共扫描目标文件: {total} 个")
    print(f"成功转换为 UTF-8: {converted} 个")
    print(f"已是 UTF-8 (跳过): {skipped} 个")
    print(f"转换失败 (需手动检查): {failed} 个")
    print("="*40)

if __name__ == '__main__':
    convert_to_utf8()
    input("\n按回车键退出...") # 防止双击运行时窗口一闪而过