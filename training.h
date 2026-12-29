#pragma once
struct Training {
  enum Mode {
    Menu,
    Listen,
    Repeat,
    Write,
    Tone,
    Typing,
    Stars,
    Errors,
    Due,
    Stats
  };
  Mode mode = Menu;
  bool active = false, shown = false;
  int deck = 0, pos = 0, cn = 0, result = 0, chosen = 0;
  string entry, feedback, word, hint, reading;
  vector<string> list;
  vector<Zone> buttons;
  Writing pen;
  PracticeAudio audio;
  vector<pair<int, int>> single;
  vector<string> candidates;
  string names[10] = {"强化练习", "英文听写", "英语跟读",   "汉字听写",
                      "声调检测", "中文打字", "英文生词本", "错题本",
                      "到期复习", "学习统计"};
  void init() {
    if (!single.empty())
      return;
    for (int l = 0; l <= 6; l++)
      for (int i = 0; i < int(chinese.decks[l].size()); i++) {
        auto &r = chinese.decks[l][i];
        if (r.chars.size() > 1 && r.plain.size() <= 32)
          phrases.emplace_back(l, i);
        if (r.chars.size() >= 2 && r.chars.size() <= 4)
          shortWords.emplace_back(l, i);
      }
    for (int l = 1; l <= 7; l++)
      for (int i = 0; i < int(chinese.decks[l].size()); i++)
        if (chinese.decks[l][i].chars.size() == 1)
          single.emplace_back(l, i);
  }
  int statsPage = 0, statsView = 0, starGroup = 0;
  string starQuery;
  bool filtering = false, batch = false;
  bool multiTone = false, article = false, locked = false;
  int articleId = 0, syllablePage = 0;
  vector<string> articleChars;
  vector<pair<int, int>> shortWords;
  string articleTitle;
  long long elapsed = 0;
  void openArticle() {
    article = true;
    phrase = false;
    typed = attempts = correctCount = 0;
    elapsed = 0;
    began = nowMs();
    entry.clear();
    feedback.clear();
    candidates.clear();
    articleChars.clear();
    shown = false;
    auto count = int(toolbox.poems.size());
    for (int tries = 0; tries < count + 12; tries++) {
      auto body = articleId < count ? toolbox.poems[articleId].body
                                    : toolbox.notes[articleId - count];
      articleTitle = articleId < count
                         ? toolbox.poems[articleId].title
                         : "笔记 " + to_string(articleId - count + 1);
      for (auto &ch : wrap(body, 1)) {
        if (ch.size() != 3)
          continue;
        vector<uint32_t> cp;
        utf8Decode(ch, cp);
        if (!cp.empty() && cp[0] >= 0x4e00 && cp[0] <= 0x9fff &&
            hanzi.byChar.count(cp[0]))
          articleChars.push_back(ch);
      }
      if (!articleChars.empty())
        break;
      articleId = (articleId + 1) % (count + 12);
    }
    word = articleChars.empty() ? "" : articleChars.front();
  }
  void articleKey(string k) {
    if (k == "返回" || k == "单字") {
      article = false;
      start(Typing);
      return;
    }
    if (k == "下篇" || k == "笔记") {
      articleId = k == "笔记"
                      ? int(toolbox.poems.size())
                      : (articleId + 1) % (int(toolbox.poems.size()) + 12);
      openArticle();
      return;
    }
    if (k == "重试") {
      openArticle();
      return;
    }
    if (shown)
      return;
    if (k == "下一组") {
      if (!candidates.empty())
        chosen = chosen + 5 >= int(candidates.size()) ? 0 : chosen + 5;
      return;
    }
    if (find(candidates.begin(), candidates.end(), k) != candidates.end()) {
      attempts++;
      bool ok = k == word;
      progress.answer("文章|" + word, "逐字打字", ok);
      if (ok) {
        typed++;
        correctCount++;
        feedback = "正确";
        if (typed == int(articleChars.size())) {
          shown = true;
          elapsed = nowMs() - began;
          feedback = "本篇完成";
        } else
          word = articleChars[typed];
      } else
        feedback = "误选 " + k + "，请重试";
      entry.clear();
      candidates.clear();
      chosen = 0;
      return;
    }
    if (k == "删除" && !entry.empty())
      entry.pop_back();
    if (k.size() == 1 && entry.size() < 7)
      entry += k;
    findChars();
  }
  bool retry = false, phrase = false;
  pair<int, int> phraseIndex = {0, 0};
  vector<pair<int, int>> phrases;
  long long began = 0;
  int typed = 0, attempts = 0, correctCount = 0;
  string kind() {
    auto &s = list[result];
    return s.find('|') == string::npos ? "" : s.substr(0, s.find('|'));
  }
  auto &lesson() {
    auto [l, i] = mode == Tone && multiTone  ? shortWords[syllablePage]
                  : mode == Typing && phrase ? phraseIndex
                                             : single[cn];
    return chinese.decks[l][i];
  }
  auto &strokes() { return chinese.paths.at(lesson().chars.front()); }
  void open(int d, int p) {
    init();
    cn = clamp(progress.singleIndex, 0, max(0, int(single.size()) - 1));
    deck = d;
    pos = p;
    active = true;
    mode = Menu;
    buttons.clear();
  }
  void start(Mode m) {
    if (!locked && (m == Tone || m == Typing || m == Write))
      cn = clamp(progress.singleIndex, 0, max(0, int(single.size()) - 1));
    mode = m;
    article = false;
    if (m == Stats)
      statsPage = statsView = 0;
    if (m == Typing) {
      began = nowMs();
      typed = attempts = correctCount = 0;
    }
    list.clear();
    buttons.clear();
    result = 0;
    if (m >= Stars && m <= Due)
      for (auto &[k, v] : progress.cards)
        if (m == Stars    ? v.star && k.find(starQuery) != string::npos &&
                                (!starGroup || progress.groups[k] == starGroup)
            : m == Errors ? v.error
                          : v.due <= time(nullptr))
          list.push_back(k);
    load();
  }
  void load() {
    buttons.clear();
    audio.clear();
    entry.clear();
    feedback.clear();
    shown = false;
    word.clear();
    hint.clear();
    pen.reset();
    pen.guide = false;
    diagnosis.clear();
    candidates.clear();
    chosen = 0;
    if (mode == Listen || mode == Repeat) {
      auto &r = dict.entries[dict.decks[deck][pos]];
      word = string(r.key);
      hint = string(r.meaning);
      auto wav = englishWave(word);
      audio.model.clear();
      if (wav && wav->sample_rate > 0) {
        for (int i = 0; i * double(wav->sample_rate) / 11025 < wav->num_samples;
             i++)
          audio.model.push_back(
              wav->samples[int(i * double(wav->sample_rate) / 11025)]);
      }
      if (mode == Repeat)
        audio.demo = pitchTrace(audio.model, 11025);
    } else if (mode >= Write && mode <= Typing) {
      auto &r = lesson();
      word = r.word;
      reading = r.py;
      hint = r.english;
      audio.setModel(chinese.file, r.start, r.length);
    } else if (!list.empty()) {
      auto &key = list[result];
      word = key.substr(key.find('|') + 1);
      hint = progress.cards.at(key).hint;
    }
  }
  string diagnosis;
  string correction() {
    auto &ref = strokes();
    for (size_t i = 0; i < ref.size(); i++) {
      string prefix = "第" + to_string(i + 1) + "笔";
      if (i >= pen.ink.size())
        return prefix + "未写";
      auto why = checkStroke(ref[i], pen.ink[i]);
      if (!why.empty())
        return prefix + " " + strokeTip(why);
    }
    return pen.ink.size() > ref.size()
               ? "多写了" + to_string(pen.ink.size() - ref.size()) + "笔"
               : "笔顺与轨迹相符";
  }
  static string strokeTip(const string &why) {
    if (why == "Follow to the end")
      return "注意收笔";
    if (why == "Try a smoother line")
      return "减少折返";
    if (why == "Follow the guide")
      return "注意走势";
    return "注意起笔";
  }
  void next() {
    if (mode <= Repeat)
      pos = (pos + 1) % dict.decks[deck].size();
    else if (mode == Tone && multiTone)
      syllablePage = (syllablePage + 1) % shortWords.size();
    else if (mode == Typing && phrase) {
      auto it = find(phrases.begin(), phrases.end(), phraseIndex);
      phraseIndex =
          it == phrases.end() || ++it == phrases.end() ? phrases.front() : *it;
    } else if (mode <= Typing)
      cn = (cn + 1) % single.size();
    else if (!list.empty())
      result = (result + 1) % list.size();
    load();
  }
  // Compare overall proportions and the distribution of ink across both axes.
  static array<double, 4> shape(const vector<Stroke> &curves) {
    int left = 1024, right = 0, top = 1024, bottom = 0;
    double count = 0, x = 0, y = 0;
    for (auto &stroke : curves) {
      if (stroke.empty())
        continue;
      double len = lengthOf(stroke);
      for (int i = 0; i <= 12; i++) {
        auto p = along(stroke, len * i / 12);
        left = min(left, p.x);
        right = max(right, p.x);
        top = min(top, p.y);
        bottom = max(bottom, p.y);
        x += p.x < 512;
        y += p.y < 512;
        count++;
      }
    }
    return {(right - left) / 1024., (bottom - top) / 1024., x / max(1., count),
            y / max(1., count)};
  }
  int structure() {
    auto ref = shape(strokes()), own = shape(pen.ink);
    double err = 0;
    for (int i = 0; i < 4; i++)
      err += abs(ref[i] - own[i]);
    return clamp(int(round(100 - 100 * err)), 0, 100);
  }
  int writingScore() {
    auto &s = strokes();
    if (pen.ink.empty())
      return 0;
    double error = 0;
    for (size_t i = 0; i < min(s.size(), pen.ink.size()); i++) {
      auto &a = s[i];
      auto &b = pen.ink[i];
      if (b.size() < 2) {
        error += 1;
        continue;
      }
      double x = lengthOf(a), y = lengthOf(b);
      double track = 0;
      for (int j = 0; j <= 12; j++)
        track +=
            min(1.,
                distanceOf(along(a, x * j / 12), along(b, y * j / 12)) / 230.) /
            13;
      double endpoints = min(1., (distanceOf(a.front(), b.front()) +
                                  distanceOf(a.back(), b.back())) /
                                     360.);
      double lengthError = abs(x - y) / max(1., max(x, y));
      error += .65 * track + .20 * endpoints + .15 * lengthError;
    }
    return clamp(int(round(100 * (min(s.size(), pen.ink.size()) - error) /
                           max(s.size(), pen.ink.size()))),
                 0, 100);
  }
  static int tone(const Contour &trace) {
    vector<float> v;
    for (auto f : trace)
      if (f > 0)
        v.push_back(12 * log2(f));
    if (v.size() < 15)
      return 0;
    auto median = [&](int part) {
      vector<float> a(v.begin() + v.size() * part / 3,
                      v.begin() + v.size() * (part + 1) / 3);
      sort(a.begin(), a.end());
      return a[a.size() / 2];
    };
    float a = median(0), b = median(1), c = median(2);
    // Octave jumps and unstable pitch are not reliable tone observations.
    if (max({a, b, c}) - min({a, b, c}) > 11)
      return 0;
    int unstable = 0;
    for (size_t i = 1; i < v.size(); i++)
      unstable += abs(v[i] - v[i - 1]) > 6;
    if (unstable * 5 > int(v.size()))
      return 0;
    if (a - b > 1 && c - b > 1)
      return 3;
    if (c - a > 1.6)
      return 2;
    if (a - c > 1.6)
      return 4;
    return 1;
  }
  static string toneParts(const Contour &trace, string expected) {
    int first = 0, last = int(trace.size());
    while (first < last && !trace[first])
      first++;
    while (first < last && !trace[last - 1])
      last--;
    int n = expected.size(), begin = first;
    string result;
    for (int j = 0; j < n; j++) {
      int end = first + (last - first) * (j + 1) / n;
      if (j + 1 < n)
        for (int d = 0; d <= 4; d++) {
          if (end - d > begin && !trace[end - d]) {
            end -= d;
            break;
          }
          if (end + d < last && !trace[end + d]) {
            end += d;
            break;
          }
        }
      Contour local{};
      copy(trace.begin() + begin, trace.begin() + end, local.begin());
      int t = tone(local);
      result += t && expected[j] != '5' ? char('0' + t) : '?';
      begin = end;
    }
    return result;
  }
  void findChars() {
    candidates.clear();
    chosen = 0;
    if (entry.empty())
      return;
    for (auto &r : hanzi.rows) {
      if (r.kind != "字")
        break;
      string key;
      for (char ch : r.num)
        if (isalpha((unsigned char)ch))
          key += ch;
      if (article && key == entry && r.original == word &&
          find(candidates.begin(), candidates.end(), word) == candidates.end())
        candidates.push_back(word);
      if (key == entry && find(candidates.begin(), candidates.end(), r.word) ==
                              candidates.end())
        candidates.emplace_back(r.word);
    }
    if (!article && entry == lesson().plain &&
        find(candidates.begin(), candidates.end(), word) == candidates.end())
      candidates.push_back(word);
  }
  void mark(bool correct) {
    if (mode == Typing) {
      attempts++;
      correctCount += correct;
      if (correct)
        typed += lesson().chars.size();
    }
    progress.answer(
        string(mode == Listen  ? "听写|"
               : mode == Write ? "汉字|"
               : phrase        ? "词句|"
                               : "打字|") +
            word,
        mode >= Write && mode <= Typing ? reading + " " + hint : hint, correct);
    shown = true;
    feedback = correct ? "答对了" : "再练一次";
  }
  void act(string k) {
    if (article) {
      if (locked && k == "返回") {
        article = false;
        mode = Menu;
        return;
      }
      if (locked && (k == "下篇" || k == "笔记"))
        return;
      articleKey(k);
      return;
    }
    if (locked && (k == "下一个" || k == "文章" || k == "词句" || k == "单字"))
      return;
    if (mode == Typing && k == "文章") {
      openArticle();
      return;
    }
    if (mode == Tone && !audio.busy() && (k == "多音节" || k == "单音节")) {
      multiTone = !multiTone;
      load();
      return;
    }
    if (filtering) {
      if (k == "查找" || k == "返回") {
        filtering = false;
        start(Stars);
      } else if (k == "删除") {
        if (!starQuery.empty())
          starQuery.pop_back();
      } else if (k == "清空")
        starQuery.clear();
      else if (k.size() == 1 && starQuery.size() < 20)
        starQuery += k;
      return;
    }
    if (mode == Stars && batch) {
      if (k == "设重点" || k == "设易混" || k == "清分组") {
        int group = k == "设重点" ? 1 : k == "设易混" ? 2 : 0;
        for (auto &item : list)
          progress.groups[item] = group;
        progress.save();
      }
      batch = false;
      start(Stars);
      return;
    }
    if (mode == Stars) {
      if (k == "批量") {
        batch = true;
        buttons.clear();
        return;
      }
      if (k == "搜索") {
        filtering = true;
        buttons.clear();
        return;
      }
      if (k == "全部" || k == "重点" || k == "易混") {
        starGroup = (starGroup + 1) % 3;
        start(Stars);
        return;
      }
      if (k == "分组" && !list.empty()) {
        int &g = progress.groups[word];
        g = (g + 1) % 3;
        progress.save();
        start(Stars);
        return;
      }
    }
    if (mode == Stats && k != "返回") {
      if (k == "切换") {
        statsView = (statsView + 1) % 3;
        statsPage = 0;
      }
      if (k == "上页" && statsPage)
        statsPage--;
      if (k == "下页" &&
          (statsPage + 1) * 6 <
              int(statsView == 1 ? progress.categories[progress.today()].size()
                                 : progress.days.size()))
        statsPage++;
      return;
    }
    if (k == "返回") {
      audio.clear();
      pen.animation = 0;
      buttons.clear();
      if (mode == Menu)
        active = false;
      else
        mode = Menu;
      return;
    }
    if (mode == Menu) {
      for (int i = 1; i <= 9; i++)
        if (k == names[i])
          start(Mode(i));
      return;
    }
    if (mode == Stats || (mode >= Stars && list.empty()))
      return;
    if (audio.mic && k != "停止" && k != "录音")
      return;
    if (audio.player.valid())
      return;
    if (k == "专项" && mode == Stars) {
      retry = true;
      return;
    }
    if (k == "原题重练") {
      retry = true;
      return;
    }
    if (k == "词句" || k == "单字") {
      phrase = !phrase;
      start(Typing);
      return;
    }
    if (mode == Typing && phrase && k == "提交" && !shown && !entry.empty()) {
      mark(entry == lesson().plain);
      return;
    }
    if (!locked && k == "跳百字") {
      cn = ((cn / 100 + 1) * 100) % single.size();
      progress.singleIndex = cn;
      progress.save();
      load();
      return;
    }
    if (k == "下一个") {
      next();
      if (!locked && (mode == Write || (mode == Tone && !multiTone) ||
                      (mode == Typing && !phrase))) {
        progress.singleIndex = cn;
        progress.save();
      }
      return;
    }
    if (k == "重试") {
      load();
      return;
    }
    if (k == "示范") {
      if (audio.model.empty())
        audio.status = "Audio unavailable";
      else
        audio.play(false);
      return;
    }
    if (k == "回放") {
      audio.play(true);
      return;
    }
    if (k == "对比") {
      audio.play(false, true);
      return;
    }
    if (k == "录音" || k == "停止") {
      audio.record();
      return;
    }
    if (k == "归档" && mode == Errors && !list.empty() && kind().empty()) {
      auto &card = progress.cards.at(list[result]);
      card.error = false;
      card.due = time(nullptr) + 86400;
      progress.save();
      start(Errors);
      return;
    }
    if (k == "移除") {
      progress.star(word, hint);
      list.erase(list.begin() + result);
      if (result >= int(list.size()))
        result = 0;
      load();
      return;
    }
    if (k == "收藏") {
      progress.star(word, hint);
      feedback = progress.cards.count(word) && progress.cards.at(word).star
                     ? "已收藏"
                     : "已移除";
      return;
    }
    if (mode == Write && k == "跟写") {
      pen.reset();
      pen.guide = true;
      shown = false;
      feedback.clear();
      diagnosis.clear();
      buttons.clear();
      return;
    }
    if (mode == Write && k == "笔顺") {
      pen.animation = nowMs();
      return;
    }
    if (mode == Write && pen.guide && k == "提交")
      return;
    if (k == "撤销" && !shown && !pen.ink.empty()) {
      pen.ink.pop_back();
      feedback.clear();
      return;
    }
    if (k == "清空") {
      pen.reset();
      shown = false;
      feedback.clear();
      return;
    }
    if (k == "翻面") {
      shown = !shown;
      return;
    }
    if (k == "下一组") {
      if (!candidates.empty())
        chosen = (chosen + 5 >= int(candidates.size()) ? 0 : chosen + 5);
      return;
    }
    if (k == "记得" || k == "忘了") {
      progress.assess(list[result], k == "记得");
      list.erase(list.begin() + result);
      if (result >= int(list.size()))
        result = 0;
      load();
      return;
    }
    if (shown)
      return;
    if (mode == Typing && k.size() > 2 &&
        find(candidates.begin(), candidates.end(), k) != candidates.end()) {
      mark(k == word);
      return;
    }
    if (k == "提交") {
      if (mode == Write && !pen.ink.empty()) {
        int n = writingScore();
        diagnosis = correction();
        mark(n >= 70 && strokes().size() == pen.ink.size());
        feedback = "轨迹 " + to_string(n) + "   结构 " + to_string(structure());
      } else if (mode == Listen && !entry.empty())
        mark(entry == word);
      return;
    }
    if (k == "删除") {
      if (!entry.empty())
        entry.pop_back();
    } else if (k.size() == 1 &&
               entry.size() < (mode == Typing && phrase ? 32 : 20))
      entry += k;
    if (mode == Typing && !phrase)
      findChars();
  }
  void touch(int x, int y, bool up) {
    if (mode == Write && !shown && !pen.animation) {
      if (!up) {
        pen.point(x, y);
        return;
      }
      if (!pen.pen.empty()) {
        pen.point(x, y);
        if (pen.guide) {
          pen.finish(strokes());
          feedback = pen.ink.size() == strokes().size() ? "跟写完成"
                     : pen.status == "Good stroke"      ? "正确"
                                                        : strokeTip(pen.status);
          return;
        }
        if (pen.ink.size() < 48)
          pen.ink.push_back(move(pen.pen));
        pen.pen.clear();
        return;
      }
    }
    if (up)
      for (auto &z : buttons)
        if (x >= z.x && y >= z.y && x < z.x + z.w && y < z.y + z.h) {
          act(z.action);
          return;
        }
  }
  void render(Canvas &t, Canvas &c) {
    drawBase(t);
    drawBase(c);
    buttons.clear();
    auto accent = gLight ? gAccent.dark : gAccent.band;
    auto line = [&](string s, int y, int n, uint32_t color) {
      if (s.empty())
        return;
      if (all_of(s.begin(), s.end(), [](unsigned char c) { return c < 128; }))
        t.text(s, 320, y, n, color, true, 1, 516);
      else
        label(t, wrap(s, 515 / n)[0], 320, y, n, color);
    };
    auto btn = [&](string k, int x, int y, int w, int h, bool hi = false) {
      c.box(x, y, w, h, cardStyle(hi));
      label(c, k, x + w / 2, y + h / 2 - 12, 24, hi ? accent : C_INK);
      buttons.push_back({x, y, w, h, k});
    };
    t.text("BANANA / STUDY", 24, 22, 25, accent, true);
    label(t, names[mode], 531, 23, 23, C_INK);
    t.box(20, 65, 600, 390, sheetStyle());
    t.box(36, 82, 568, 350, cardStyle(false));
    if (filtering) {
      line("生词检索", 140, 30, accent);
      line(starQuery + "_", 230, 24, C_INK);
      int y = 70;
      for (string keys : {"qwertyuiop", "asdfghjkl", "zxcvbnm"}) {
        int x = 320 - 30 * int(keys.size());
        for (char ch : keys) {
          btn(string(1, ch), x + 2, y, 56, 75);
          x += 60;
        }
        y += 88;
      }
      btn("删除", 22, 355, 185, 80);
      btn("清空", 222, 355, 185, 80);
      btn("查找", 422, 355, 192, 80, true);
      return;
    }
    if (mode == Stars && batch) {
      line("批量分组", 145, 33, accent);
      line("当前筛选共 " + to_string(list.size()) + " 个生词", 230, 25, C_INK);
      btn("设重点", 22, 80, 290, 100);
      btn("设易混", 325, 80, 290, 100);
      btn("清分组", 22, 204, 593, 100);
      btn("取消", 22, 335, 593, 100);
      return;
    }
    if (mode == Stars) {
      btn("搜索", 22, 8, 136, 56);
      btn(starGroup == 0   ? "全部"
          : starGroup == 1 ? "重点"
                           : "易混",
          175, 8, 136, 56);
      btn("分组", 328, 8, 136, 56);
      btn("专项", 481, 8, 135, 56, true);
      if (!list.empty())
        line(progress.groups[word] == 1   ? "重点"
             : progress.groups[word] == 2 ? "易混"
                                          : "未分组",
             100, 19, C_MUTED);
    } else
      label(c, names[mode], 320, 20, 27, C_INK);
    if (mode == Menu || mode == Stats) {
      auto d = progress.days[progress.today()];
      int due = 0, bad = 0;
      for (auto &[k, v] : progress.cards) {
        due += v.due <= time(nullptr);
        bad += v.error;
      }
      line("今日学习", 110, 32, accent);
      line(progress.today(), 158, 21, C_MUTED);
      line(to_string(d.right) + " / " + to_string(d.attempts) + "   " +
               to_string(d.attempts ? 100 * d.right / d.attempts : 0) + "%",
           205, 34, C_INK);
      line("答对数 / 提交数     正确率", 251, 20, C_MUTED);
      line("到期 " + to_string(due) + "    错题 " + to_string(bad), 302, 26,
           accent);
      line(progress.failed ? "保存失败"
                           : "活跃时间 " + to_string(d.seconds / 60) + " 分钟",
           365, 22, C_INK);
      if (mode == Menu)
        for (int i = 0; i < 9; i++)
          btn(names[i + 1], 21 + 201 * (i % 3), 68 + 104 * (i / 3), 191, 92,
              i == 7);
      else {
        line("今日自评 " + to_string(progress.selfChecks[progress.today()]) +
                 " 次",
             335, 18, C_MUTED);
        int y = 56, skip = statsPage * 6;
        if (statsView == 1) {
          for (auto &[k, v] : progress.categories[progress.today()]) {
            if (skip-- > 0)
              continue;
            if (y > 284)
              break;
            label(c,
                  k + "   " + to_string(v.right) + " / " +
                      to_string(v.attempts),
                  320, y, 22, C_INK);
            y += 42;
          }
        } else
          for (auto it = progress.days.rbegin();
               it != progress.days.rend() && y < 305; ++it) {
            if (skip-- > 0)
              continue;
            if (statsView == 2) {
              auto &v = it->second;
              int pct = v.attempts ? 100 * v.right / v.attempts : 0;
              label(c, it->first, 133, y, 20, C_INK);
              c.fill(c.U(248), c.U(y + 4), c.U(3 * pct), c.U(13), accent);
              label(c, to_string(pct) + "%", 579, y, 18, C_INK);
              y += 42;
              continue;
            }
            auto &v = it->second;
            c.text(it->first + "    " + to_string(v.right) + " / " +
                       to_string(v.attempts) + "    " +
                       to_string(v.seconds / 60) + " min",
                   320, y, 23, C_INK, true, 1);
            y += 42;
          }
        label(c,
              statsView == 0   ? "日期   答对 / 提交   分钟"
              : statsView == 1 ? "今日分类"
                               : "历史正确率",
              320, 310, 20, accent);
        btn("上页", 22, 342, 188, 48);
        btn("切换", 223, 342, 188, 48, true);
        btn("下页", 424, 342, 188, 48);
        btn("返回", 22, 397, 590, 58);
        return;
      }
      btn("返回", 22, 390, 594, 66);
      return;
    }
    if (mode >= Stars) {
      if (list.empty()) {
        line("暂无待练条目", 225, 30, C_INK);
        btn("返回", 25, 385, 590, 66);
        return;
      }
      line(kind(), 100, 20, C_MUTED);
      line(word, 142, 36, accent);
      if (shown) {
        auto parts = wrap(hint, 22);
        for (int i = 0; i < min(3, int(parts.size())); i++)
          line(parts[i], 204 + i * 28, 22, C_INK);
      } else
        line("回想答案后翻面", 227, 23, C_INK);
      line(feedback, 295, 22, accent);
      line(to_string(result + 1) + " / " + to_string(list.size()), 364, 23,
           C_MUTED);
      btn("翻面", 22, 75, 594, 90, true);
      btn("忘了", 22, 180, 288, 82);
      btn("记得", 326, 180, 290, 82, true);
      if (!kind().empty())
        btn("原题重练", 22, 275, 288, 82, true);
      if (mode == Errors && kind().empty())
        btn("归档", 22, 275, 288, 82);
      if (mode == Stars)
        btn("移除", 22, 275, 288, 82);
      btn("下一个", 326, 275, 290, 82);
      if (mode == Stars) {
        btn("批量", 22, 377, 288, 76);
        btn("返回", 326, 377, 290, 76);
      } else
        btn("返回", 22, 377, 594, 76);
      return;
    }
    if (mode == Repeat || mode == Tone) {
      line(word, 100, 38, accent);
      line(mode == Tone ? reading : hint, 150, 22, C_INK);
      drawPitch(t, audio.demo, 185, "MODEL", accent);
      drawPitch(t, audio.user, 233, "YOU", C_INK);
      string tip = audio.mic ? "正在录音" : audio.warning;
      if (mode == Tone && multiTone && tip.empty()) {
        tip = "目标 " + lesson().tones + "  估测 " +
              toneParts(audio.user, lesson().tones);
      } else if (mode == Tone && tip.empty()) {
        int n = tone(audio.user);
        int expected = lesson().tones[0] - '0';
        tip = expected == 5 ? "轻声不判定"
              : !n          ? "请录制单个音节"
                            : "目标 " + to_string(expected) + " 声   检测 " +
                                  to_string(n) + " 声";
      }
      line(tip.empty() ? feedback : tip, 295, 23, accent);
      if (!audio.take.empty() && !audio.mic)
        line("录音 " + to_string(audio.take.size() / 16) + " ms", 338, 18,
             C_INK);
      if (mode == Tone)
        btn(multiTone ? "单音节" : "多音节", 475, 7, 140, 54);
      line(audio.status, 381, 17, C_MUTED);
      vector<string> a = {"示范", audio.mic ? "停止" : "录音",      "回放",
                          "对比", mode == Repeat ? "收藏" : "重试", "下一个"};
      for (int i = 0; i < 6; i++)
        btn(a[i], 22 + 303 * (i % 2), 75 + 100 * (i / 2), 290, 88, i == 1);
      btn("返回", 22, 385, 594, 68);
      return;
    }
    if (mode == Write) {
      if (!locked)
        btn("跳百字", 475, 7, 140, 54);
      line(to_string(cn + 1) + " / " + to_string(single.size()), 91, 16,
           C_MUTED);
      line(shown || pen.guide ? word : "听音写字", 120, 48, accent);
      line(shown || pen.guide ? reading : hint, 205, 24, C_INK);
      line(feedback, 270, 29, accent);
      line(pen.animation ? "观察笔画顺序"
           : pen.guide   ? "从亮点起笔，沿线跟写"
           : shown       ? "点跟写练习，点重试再听写"
           : audio.status == "Listen, then record your voice"
               ? "点示范听音，在下屏写字"
               : audio.status,
           365, 20, C_MUTED);
      if (pen.guide)
        line("已写 " + to_string(pen.ink.size()) + " / " +
                 to_string(strokes().size()) + " 笔",
             320, 22, C_INK);
      else if (shown)
        line(diagnosis, 320, 22, C_INK);
      if (pen.guide || pen.animation)
        pen.render(c, strokes(), accent);
      else
        pen.render(c, {}, accent);
      string k[] = {"示范", "撤销", "清空", "提交", "下一个", "返回"};
      if (shown || pen.guide) {
        k[3] = "重试";
        if (shown) {
          k[1] = "跟写";
          k[2] = "笔顺";
        } else
          k[0] = "笔顺";
      }
      for (int i = 0; i < 6; i++)
        btn(k[i], 416, 68 + i * 65, 198, 57, i == 3);
      return;
    }
    if (article) {
      line(articleTitle + "  " + to_string(typed) + "/" +
               to_string(articleChars.size()),
           100, 20, accent);
      string current;
      for (int i = typed; i < min(typed + 18, int(articleChars.size())); i++)
        current += articleChars[i];
      line(current, 142, 26, C_INK);
      line("当前 " + word + "   " + entry, 193, 25, accent);
      line(feedback, 245, 22, C_INK);
      line(to_string(typed * 60000 /
                     max(1000LL, shown ? elapsed : nowMs() - began)) +
               " 字/分   正确率 " + to_string(100 * typed / max(1, attempts)) +
               "%",
           325, 22, C_MUTED);
    } else {
      if (mode == Typing && !locked)
        btn("文章", 480, 6, 133, 52);
      line(mode == Typing || shown ? word : "听音拼写", 121, 41, accent);
      line(entry + "_", 202, entry.size() > 20 ? 17 : 26, accent);
      if (mode == Typing) {
        line(to_string(typed * 60000 / max(1000LL, nowMs() - began)) +
                 " 字/分   正确率 " +
                 to_string(correctCount * 100 / max(1, attempts)) + "%",
             382, 19, C_MUTED);
      }
      line(feedback, 264, 22, accent);
      line(mode == Typing && phrase
               ? (shown ? lesson().plain : "连续输入全拼后提交")
           : mode == Typing ? "输入全拼后点选汉字"
           : shown          ? hint
                            : audio.status,
           337, 20, C_MUTED);
    }
    string keys[] = {"qwertyuiop", "asdfghjkl", "zxcvbnm"};
    for (int i = 0; i < 3; i++) {
      int x = 320 - int(keys[i].size()) * 30;
      for (char ch : keys[i]) {
        btn(string(1, ch), x + 3, 70 + i * 76, 54, 69);
        x += 60;
      }
    }
    if (mode == Typing && phrase) {
      btn("单字", 22, 304, 288, 66);
      btn("提交", 326, 304, 290, 66, true);
    } else if (mode == Typing) {
      for (int i = 0; i < 5 && chosen + i < int(candidates.size()); i++)
        btn(candidates[chosen + i], 22 + 99 * i, 304, 92, 66, true);
      btn(candidates.empty() ? "词句" : "下一组", 518, 304, 100, 66);
    } else {
      btn("示范", 22, 304, 188, 66);
      btn("收藏", 224, 304, 188, 66);
      btn("提交", 425, 304, 188, 66, true);
    }
    string bottom[] = {"返回", "删除", article ? "笔记" : "重试",
                       article ? "下篇" : "下一个"};
    for (int i = 0; i < 4; i++)
      btn(bottom[i], 22 + 151 * i, 386, 141, 68);
  }
} training;
