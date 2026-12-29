# Banana Study 安装指南

[打开最新发布页](https://github.com/zjz1012/bananos-study/releases/latest)

1. 关闭掌机，取出系统卡并连接电脑。打开 BananaOS 数据分区的根目录，也就是掌机上的 `/data`。以下路径均相对于这个目录，不要另建一层 `data`。
2. 在电脑上解压 `banana-study.zip`。将解压出的 `store/apps/study` 文件夹复制到卡上的 `store/apps/` 下。缺少上级目录时可新建。保留其他应用，避免替换整个 `store` 文件夹。
3. 检查卡上有 `store/apps/study/banana-study`、`store/apps/study/Study.app`、`dictionary.tsv` 等文件。`Study.app` 是空的启动标记，请保留。
4. 备份卡上的 `banana/systems.conf`。用 UTF-8 纯文本编辑器打开，在文件末尾另起一行追加下面的配置，保存后确认文件名没有多出 `.txt`。若文件不存在，可把包内的 `systems.conf.example` 复制到 `banana/` 并改名为 `systems.conf`。已有 `[study]` 时只更新这一段。

```ini
[study]
name = 学习中心
maker = Banana
folder = /data/store/apps/study
ext = app
run = /data/store/apps/study/banana-study %ROM%
```

5. 安全弹出卡，插回掌机并开机。在 BananaOS 主菜单选择「学习中心」，打开 `Study`。首页按 **L** 进入汉语字典，**X** 进入中文学习，**Y** 进入拼音字典，**B** 返回。

## 升级与卸载

- **升级**：先备份 `store/apps/study/` 下的 `progress.txt`、`mandarin-progress.txt`、`hanzi-notebook.txt` 和 `learning-v2.txt`（如果存在），再合并复制新版应用目录，覆盖同名程序和资源。保留上述学习记录，无需重复追加配置。
- **卸载**：备份学习记录后移除 `store/apps/study/`，仅删除 `banana/systems.conf` 中的 `[study]` 段，保留其他机种配置，重启掌机。

## 常见问题

- **菜单没有入口**：检查配置文件路径、文件扩展名和 `Study.app`，确认没有多套一层 `study` 目录。
- **启动后立即返回**：确认整个应用文件夹已复制完整。若使用支持 Unix 权限的文件系统，可在掌机终端执行 `chmod +x /data/store/apps/study/banana-study`。
- **录音不可用**：检查设备是否提供可用的麦克风输入。跟读录音仅保留在内存中。

## v0.3.0 开发版体验

从 [开发分支构建记录](https://github.com/zjz1012/bananos-study/actions/workflows/study.yml?query=branch%3Afeature%2Fv0.3.0) 选择通过的构建，登录 GitHub 下载 `study-arm64`。解开外层压缩包后，按本文步骤安装里面的 `banana-study.zip`。从 v0.2.0 升级沿用现有进度格式。

首页按 R 打开「强化练习」。

- 在「汉字听写」点示范，写完后提交。上屏显示整字得分和按笔顺找到的第一处偏差。得分反映整体轨迹，单笔提示用于细练，及格时也可能出现提示。
- 点「笔顺」观看动画。点「跟写」从亮点起笔，当前笔通过后才进入下一笔。跟写不计分。点「重试」回到同一字的无提示听写。
- 在「英语跟读」或「声调检测」录音后，比较 MODEL（示范）与 YOU（自己）的音高走势。每行按各自时长铺满，空白段表示未检出稳定音高。点「对比」依次试听。音高图不能判断单词是否读对。
- 若提示声音太轻，靠近麦克风再录。若出现削波提示，稍微拉开距离。出现这两种提示时，声调页暂停显示检测结果，仍可回放录音。
