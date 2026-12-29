# Banana Study · BananaOS 学习中心

适用于 Anbernic RG DS / RG DS Plus 的原生双屏离线学习应用。上屏显示词条与示范，下屏支持触摸键盘、手写查字和跟读录音。

[![Study ARM64](https://github.com/zjz1012/bananos-study/actions/workflows/study.yml/badge.svg)](https://github.com/zjz1012/bananos-study/actions/workflows/study.yml)

<table>
  <tr>
    <th width="25%">学习中心</th>
    <th width="25%">手写查字</th>
    <th width="25%">普通话跟读</th>
    <th width="25%">单词补全</th>
  </tr>
  <tr>
    <td width="25%"><a href="docs/640-home.png"><img src="docs/640-home.png" width="200" alt="学习中心双屏截图"></a></td>
    <td width="25%"><a href="docs/handwriting.png"><img src="docs/handwriting.png" width="200" alt="手写查字双屏截图"></a></td>
    <td width="25%"><a href="docs/640-zh-speak.png"><img src="docs/640-zh-speak.png" width="200" alt="普通话跟读双屏截图"></a></td>
    <td width="25%"><a href="docs/640-spell1.png"><img src="docs/640-spell1.png" width="200" alt="单词补全双屏截图"></a></td>
  </tr>
</table>

## v0.3.1 更新

<table>
  <tr><th width="25%">文章打字</th><th width="25%">生词分组</th><th width="25%">今日分类</th><th width="25%">正确率趋势</th></tr>
  <tr><td width="25%"><a href="docs/640-article.png"><img src="docs/640-article.png" width="200" alt="文章打字"></a></td><td width="25%"><a href="docs/640-groups.png"><img src="docs/640-groups.png" width="200" alt="生词分组"></a></td><td width="25%"><a href="docs/640-categories.png"><img src="docs/640-categories.png" width="200" alt="今日分类"></a></td><td width="25%"><a href="docs/640-trend.png"><img src="docs/640-trend.png" width="200" alt="正确率趋势"></a></td></tr>
  <tr><th width="25%">古诗译注</th><th width="25%">扩展计算</th><th width="25%">BASIC 输入</th><th width="25%">短词声调</th></tr>
  <tr><td width="25%"><a href="docs/640-annotation.png"><img src="docs/640-annotation.png" width="200" alt="古诗译注"></a></td><td width="25%"><a href="docs/640-scientific.png"><img src="docs/640-scientific.png" width="200" alt="扩展计算"></a></td><td width="25%"><a href="docs/640-basic-input.png"><img src="docs/640-basic-input.png" width="200" alt="BASIC 输入"></a></td><td width="25%"><a href="docs/640-multi.png"><img src="docs/640-multi.png" width="200" alt="短词声调"></a></td></tr>
</table>

- 错题可连续重练，实际作答、自评分开统计。学习统计支持分类、历史翻页与正确率趋势。英文生词本支持关键词筛选、批量分组和专项听写。
- 汉字听写提供跳百字、位置记忆和结构分。中文文章打字支持古诗与本机笔记，逐字纠错并统计速度。声调支持短词分段估测。
- 计算器增加反三角函数、阶乘、记忆和历史。BASIC 新增 FOR、NEXT、INPUT、STEP 和六个程序位。笔记首行用作标题，支持全文检索。
- [安装、升级及操作](docs/INSTALL.md) · [新增资料来源](Reading-NOTICE)

## 学习工具

<table>
  <tr><th width="25%">BASIC 讲解</th><th width="25%">学习工具</th><th width="25%">古诗词</th><th width="25%">BASIC 编程</th></tr>
  <tr><td width="25%"><a href="docs/640-basic-help.png"><img src="docs/640-basic-help.png" width="200" alt="BASIC 讲解"></a></td><td width="25%"><a href="docs/640-tools.png"><img src="docs/640-tools.png" width="200" alt="学习工具"></a></td><td width="25%"><a href="docs/640-poem.png"><img src="docs/640-poem.png" width="200" alt="古诗词"></a></td><td width="25%"><a href="docs/640-basic.png"><img src="docs/640-basic.png" width="200" alt="BASIC 编程"></a></td></tr>
  <tr><th width="25%">科学计算器</th><th width="25%">单位换算</th><th width="25%">歇后语</th><th width="25%">记事本</th></tr>
  <tr><td width="25%"><a href="docs/640-calc.png"><img src="docs/640-calc.png" width="200" alt="科学计算器"></a></td><td width="25%"><a href="docs/640-units.png"><img src="docs/640-units.png" width="200" alt="单位换算"></a></td><td width="25%"><a href="docs/640-saying.png"><img src="docs/640-saying.png" width="200" alt="歇后语"></a></td><td width="25%"><a href="docs/640-note.png"><img src="docs/640-note.png" width="200" alt="记事本"></a></td></tr>
  <tr><th width="25%">错题重练</th><th width="25%">词句打字</th><th width="25%">逐笔跟写</th><th width="25%">简体释义</th></tr>
  <tr><td width="25%"><a href="docs/640-errors.png"><img src="docs/640-errors.png" width="200" alt="错题重练"></a></td><td width="25%"><a href="docs/640-phrase.png"><img src="docs/640-phrase.png" width="200" alt="词句打字"></a></td><td width="25%"><a href="docs/640-guided-retry.png"><img src="docs/640-guided-retry.png" width="200" alt="逐笔跟写"></a></td><td width="25%"><a href="docs/640-hanzi-water.png"><img src="docs/640-hanzi-water.png" width="200" alt="简体释义"></a></td></tr>
</table>


首页触摸左上角「学习工具」或按 SELECT，按 B 返回。所有工具离线使用。

- 科学计算器支持括号、幂、开方、绝对值、常用对数、自然对数、三角函数及角度和弧度切换。单位换算涵盖长度、质量、温度、面积、体积、速度和时间。
- 355 首古诗可按题名、作者或正文查找，前 24 首附译文与注释，1,600 条歇后语支持前后句检索。点「遮挡」背诵，再点「揭晓」核对。
- 记事本有 12 个位置，可用拼音选字。BASIC 练习提供四个示例及讲解，支持带行号程序的编辑、保存、执行和中止。详见 [操作说明](docs/INSTALL.md)。
- 首页按 L 进入汉语字典。简体常用义优先采用 107 条自编条目，另有 30,275 个词头的[维基词典简体参考义](Wiktionary-NOTICE)和 70,294 条[补充简体释义](Reading-NOTICE)。按检索词头去重，三表合计覆盖 84,181 / 158,934 个词头。参考义按词头合并，可能包含不同读音。未覆盖的条目仍显示原有繁体资料。原始释义保持不变。

## 安装与升级

**[下载最新版安装包 banana-study.zip](https://github.com/zjz1012/bananos-study/releases/latest/download/banana-study.zip)** · [安装、升级和卸载说明](https://github.com/zjz1012/bananos-study/releases/latest) · [SHA-256 校验文件](https://github.com/zjz1012/bananos-study/releases/latest/download/SHA256SUMS.txt)

下载后解压，将 `store/apps/study` 复制到系统卡数据分区的 `store/apps/`。首次安装将包内 `systems.conf.example` 的内容追加到卡上的 `banana/systems.conf`，保留原配置。重启后从「学习中心」打开 Study。升级前请备份 `progress.txt`、`mandarin-progress.txt`、`hanzi-notebook.txt`、`learning-v2.txt`、`note-*.txt` 和 `learn*.bas`。

完整安装步骤、配置示例和故障排查见 [安装指南](docs/INSTALL.md)。[Study ARM64](https://github.com/zjz1012/bananos-study/actions/workflows/study.yml) 中的 `study-preview` 提供截图和语音样本。QEMU 使用虚拟音频设备，硬件兼容性以真机为准。

## 英语学习与口算

- 英汉查词使用离线 ECDICT，按英文前缀检索。短语省略空格和标点输入，左右切换匹配项，释义或 A 切换长释义页。
- 单词复习点换词库或按 L/R 切换基础、中考、高考、四级、六级、考研、雅思、托福、GRE。左右换词、A 翻面。每套词库记住上次位置，按英文排序。考试标签来自 ECDICT，学习卡选取 3 至 20 个字母的单词。
- 选拼写或按 Start，点一字母或二字母切换提示长度，只输入剩余字母。X 删除，A 确认。正确时自动朗读并进入下一词，错误时保留提示重试。B 返回卡片。
- 查词、复习、拼写、打字均可点发音或按 Y，使用内置 Flite 美式英语 SLT 合成语音，经系统 ALSA 播放。合成读音可能与音标不同。打字使用当前词库，口算支持加减乘。计分按本轮提交次数统计。
- 词典及字形文件必须与程序放在一起。可使用下方独立构建流程。构建时联网取得固定版本资源，运行时无需联网。平台层及像素字体来自 [BananaLinux Randomizer](https://github.com/zjz1012/BananaLinux/tree/e8d292321b0cff20a94ea81819b388b88e3f27dc/store/apps/randomizer)，中文为 Noto Sans CJK SC。ECDICT、Flite 和字体许可见随包文件。

## Learn Chinese / 中文学习
On the home screen tap **Learn Chinese** (X). Use Deck or L/R to switch between 16 everyday phrases and six HSK 2.0 decks. These contain 4,990 study entries with usable pronunciation and stroke data, not the complete exam lists. Each deck remembers its position in mandarin-progress.txt. Keep that file and progress.txt when updating.

- **Listen / Y** plays an offline Mandarin model. **Speak / A** opens speaking practice. Tap Record to start and Stop to finish (6 seconds maximum). Replay plays your take, Compare plays the example then your take. The two graphs show estimated pitch over relative time. They do not grade pronunciation. Erase, changing lessons or leaving the speaking screen discards the recording. Audio stays in RAM. If capture fails, check microphone support; BANANA_STUDY_MIC can select an ALSA capture device.
- **Write / X** opens the tracing grid. Demo animates stroke order. Draw one stroke from the highlighted dot, then lift the pen. Hide toggles guides, Undo removes one accepted stroke, Char cycles through characters. Matching checks direction, length and path against centerlines, not calligraphy quality.
- **Pinyin** accepts letters without tones or spaces. Type v for ü. **Tones** expects one digit per character, with 5 for a neutral tone. The quiz uses written tones. Spoken tones can change in context.
- **Pinyin / 拼音字典** on the home screen (Y) opens the independent offline CC-CEDICT index. Try shui, shui3, water, or ping2guo3. Prev/Next cycle results, More cycles definitions. Listen uses recorded synthetic phrases when matched, otherwise individual synthesized syllables when available. Write requires stroke data for every character. Simplified Chinese comes before traditional Chinese. The dictionary gives English glosses.
- Build the Mandarin resources with sh make-zh.sh and sh tone.sh in a Python 3.12 environment before sh build.sh, or use the cached Study ARM64 workflow. Copy the full store directory when upgrading. The speech pack, stroke paths and lookup tables are required alongside the executable.

## 汉语字典
首页按 L 或点汉语字典进入。手写时按笔顺逐笔写字，每次抬笔更新右侧候选，点候选查看释义。支持拼音（shui、shui3）、部首、总笔画、词语和成语检索。翻页看释义和例句，点多音、组词或笔顺继续学习。语音使用拼音音节合成，可能和连读不同。

释义、书证和例词保留《重編國語辭典修訂本》的繁体原文。简体检索别名及部首、笔画按 Unicode 数据生成，和部分纸质字典的归部、读音可能不同。成语分类为与 CC-CEDICT 标签相符的条目。无对应释义的手写字形单独提示。生字本和最近 60 条查字记录仅保存在应用目录的 hanzi-notebook.txt，升级请保留。离线手写通过笔顺和轨迹匹配，连笔、大幅改变笔顺会影响候选。

## 独立构建

本仓库从 [BananaLinux 的学习中心分支](https://github.com/zjz1012/BananaLinux/tree/cba0cc5/store/apps/study) 拆出。构建不需要克隆系统源码。安装目录仍为 `/data/store/apps/study`。

在 Ubuntu 24.04 安装工作流列出的依赖。首次构建使用 Python 3.12 虚拟环境生成普通话资源，再由系统 Python 和 ARM64 交叉工具链打包。

```sh
sudo apt-get update
sudo apt-get install -y curl zip python3-venv g++-aarch64-linux-gnu qemu-user python3-pil fonts-noto-cjk imagemagick libasound2-dev fonts-dejavu-core
python3 -m venv out/venv
PATH="$PWD/out/venv/bin:$PATH" sh make-zh.sh
PATH="$PWD/out/venv/bin:$PATH" sh tone.sh
PATH=/usr/bin:$PATH sh build.sh
(cd out/package && zip -qr ../banana-study.zip .)
```

输出为 `out/banana-study.zip` 和 `out/preview/`。首次构建需要联网获取校验过的词库及模型。应用运行时无需联网。各词典、字形和口语数据的许可及来源见安装包内的 LICENSE 和 NOTICE 文件。

## 强化练习

首页右上角点「强化练习」或按 R 进入，B 返回。升级前请保留原有学习记录及新增的 `learning-v2.txt`。

- **英文听写与跟读**沿用「单词复习」选择的词库和起始位置。点示范听音，听写后提交可看答案，跟读可录制最长 6 秒、回放或对比。录音仅留在内存，切题即清除。
- **汉字听写**从 3,500 张单字卡出题，含原始 696 字和补充的 2,804 字。点示范听读音，按笔顺在下屏书写，提交后查看参考字和轨迹分数。按笔画顺序对比等距采样点，笔数一致且达到 70 分算通过。该分数只反映与参考轨迹的接近程度。
- **声调检测**支持单音节和 2 到 4 音节，按音高走势估测四声。轻声及有效帧不足时不判定。结果供观察音调走势，不评价音素和整句发音。
- **中文打字**单字输入不带声调的全拼（ü 用 v），点击候选，点下一组翻页。输入前点「词句」可连续输入全拼后提交。速度按本轮正确字数和用时估算。
- **生词与错题**可在单词复习、听写及跟读页收藏。听写、拼写、打字、拼音、声调数字题和口算答错后记入错题本。新题可点「原题重练」，旧版无题型记录可翻面自评「记得」或「忘了」。
- **间隔复习**按练习类型记录，首次正确也排入计划。新增收藏立即可复习，答错后 10 分钟重试。答对后按 1、2、4、7、15、30 天安排下一次，之后保持 30 天。重复答错会缩短复习间隔。连续三次实际答对后移出错题本，自评不计入。请确保设备时钟正确。
- **统计**按设备本地日期记录提交数、答对数和活跃时间。相邻学习操作最多计 60 秒，排除计算器、换算、笔记和编程。录音和播放不计入答题准确率。

## v0.3.1 手写与口语

在「强化练习」中，汉字听写提交后可看单笔提示、回放笔顺、逐笔跟写，再返回无提示听写。英语跟读和声调检测增加双行音高图、录音时长、低音量和削波提示。[安装与操作说明](docs/INSTALL.md)
