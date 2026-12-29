#pragma once
#include "engine.h"
struct Toolbox {
  enum Page { Home, Calc, Units, Poem, Saying, Notes, Editor, Program, Search };
  Page page = Home, library = Poem;
  bool guide = false, active = false, deg = true, hidden = false,
       confirm = false, dirty = false;
  vector<Zone> buttons;
  struct Text {
    string title, author, body;
  };
  vector<Text> poems, sayings;
  vector<int> hits;
  int idx = 0, g = 0, a = 0, b = 1, keyboard = 0, offset = 0, slot = 0,
      example = 0;
  string input, status, py, query;
  size_t cursor = 0;
  vector<string> candidates;
  filesystem::path folder;
  desk::Basic basic;
  string notes[12], source;
  int programSlot = 0, leaf = 0;
  bool explain = false, advanced = false;
  map<string, string> intro;
  string response;
  double memory = 0;
  vector<string> history;
  int historyPos = 0;
  void switchProgram() {
    if (dirty && !save(-1, input))
      return;
    programSlot = (programSlot + 1) % 6;
    ifstream in(file(-1));
    ostringstream text;
    text << in.rdbuf();
    source = in ? text.str() : "";
    open(Program);
    status = "程序 " + to_string(programSlot + 1);
  }
  vector<string> pages() {
    vector<string> rows;
    if (hits.empty())
      return rows;
    auto &r = book()[hits[idx]];
    if (explain)
      return wrap(intro.at(r.body), 22);
    if (page == Saying)
      return wrap(r.body, 22);
    string part;
    for (auto &ch : wrap(r.body, 1)) {
      part += ch;
      if (ch == "。" || ch == "！" || ch == "？" || ch == "；" || ch == "，" ||
          part.size() >= 60) {
        rows.push_back(part);
        part.clear();
      }
    }
    if (!part.empty())
      rows.push_back(part);
    return rows;
  }
  vector<string> examples = {
      "10 PRINT \"HELLO\"\n20 END",
      "10 LET A=1\n20 PRINT A*A\n30 LET A=A+1\n40 IF A<6 THEN 20\n50 END",
      "10 LET X=30\n20 PRINT SIN(X)\n30 PRINT SQRT(81)\n40 END",
      "10 LET S=0\n20 LET I=1\n30 LET S=S+I\n40 LET I=I+1\n50 IF I<11 THEN "
      "30\n60 PRINT S\n70 END"};
  vector<string> titles = {"学习工具", "科学计算器", "单位换算",
                           "古诗词",   "歇后语",     "电子记事本",
                           "编辑笔记", "BASIC",      "搜索"};
  filesystem::path file(int i) {
    return folder /
           (i < 0 ? (programSlot ? "learn-" + to_string(programSlot) + ".bas"
                                 : string("learn.bas"))
                  : "note-" + to_string(i) + ".txt");
  }
  bool load(filesystem::path dir, filesystem::path data) {
    folder = data;
    ifstream guideFile(dir / "poem-notes.tsv");
    vector<string> guides;
    for (string s; getline(guideFile, s);) {
      auto t = s.find('\t');
      if (t != string::npos)
        guides.push_back("译文 " + s.substr(t + 1));
    }
    for (auto &s : guides) {
      auto t = s.find('\t');
      if (t != string::npos)
        s.replace(t, 1, " 注释 ");
    }
    auto read = [&](string name, vector<Text> &dst) {
      dst.clear();
      ifstream in(dir / name);
      for (string row; getline(in, row);) {
        istringstream f(row);
        Text r;
        if (getline(f, r.title, '\t') && getline(f, r.author, '\t') &&
            getline(f, r.body))
          dst.push_back(r);
      }
      return !dst.empty();
    };
    for (int i = -1; i < 12; i++) {
      ifstream in(file(i));
      if (in) {
        ostringstream out;
        out << in.rdbuf();
        (i < 0 ? source : notes[i]) = out.str();
      }
    }
    if (source.empty())
      source = examples[0];
    if (!read("classics.tsv", poems) || !read("sayings.tsv", sayings) ||
        guides.size() != 24 || poems.size() < 300 || sayings.size() < 1000)
      return false;
    for (size_t i = 0; i < guides.size(); i++)
      intro[poems[i].body] = guides[i];
    return true;
  }
  bool save(int i, string s) {
    auto dest = file(i);
    auto tmp = dest.string() + ".tmp";
    ofstream out(tmp);
    out << s;
    out.close();
    if (!out || rename(tmp.c_str(), dest.c_str())) {
      status = "保存失败";
      return false;
    }
    (i < 0 ? source : notes[i]) = s;
    dirty = false;
    status = "已保存";
    return true;
  }
  vector<Text> &book() { return library == Poem ? poems : sayings; }
  void filter() {
    leaf = 0;
    explain = false;
    idx = 0;
    hits.clear();
    for (int i = 0; i < int(book().size()); i++) {
      auto &r = book()[i];
      if ((r.title + r.author + r.body).find(query) != string::npos)
        hits.push_back(i);
    }
  }
  void clearPy() {
    py.clear();
    offset = 0;
    candidates.clear();
  }
  void open(Page p) {
    leaf = 0;
    explain = false;
    response.clear();
    guide = false;
    page = p;
    buttons.clear();
    input.clear();
    status.clear();
    hidden = confirm = dirty = false;
    keyboard = 0;
    clearPy();
    basic = {};
    if (p == Poem || p == Saying) {
      library = p;
      query.clear();
      filter();
    }
    if (p == Program) {
      for (int j = 0; j < int(examples.size()); ++j)
        if (source == examples[j])
          example = j;
      input = source;
      keyboard = 3;
    }
    if (p == Editor)
      input = notes[slot];
    if (p == Search)
      input = query;
    cursor = input.size();
  }
  void match() {
    candidates.clear();
    offset = 0;
    if (py.empty())
      return;
    for (auto &r : hanzi.rows) {
      if (r.kind != "字")
        break;
      string key;
      for (unsigned char ch : r.num)
        if (isalpha(ch))
          key += ch;
      if (key == py && find(candidates.begin(), candidates.end(), r.word) ==
                           candidates.end())
        candidates.emplace_back(r.word);
    }
  }
  size_t prev() {
    size_t n = cursor;
    if (n)
      n--;
    while (n && (input[n] & 192) == 128)
      n--;
    return n;
  }
  size_t next() {
    size_t n = cursor;
    if (n < input.size())
      n++;
    while (n < input.size() && (input[n] & 192) == 128)
      n++;
    return n;
  }
  void put(string s) {
    if (input.size() + s.size() >
        (page == Program || page == Editor ? 4096u : 96u)) {
      status = "已达长度上限";
      return;
    }
    input.insert(cursor, s);
    cursor += s.size();
    dirty = true;
    status.clear();
  }
  bool tick() {
    if (!basic.running)
      return false;
    try {
      for (int i = 0; i < 12 && basic.running; i++)
        basic.step();
      status = !basic.waiting.empty() ? "请输入数值"
               : basic.running        ? "运行中 " + to_string(basic.pc)
                                      : "运行结束";
    } catch (const exception &e) {
      status = "第" + to_string(basic.pc) + "行 " + e.what();
      basic.running = false;
    }
    return true;
  }
  void act(string k) {
    using namespace desk;
    if (!basic.waiting.empty()) {
      if (k == "返回" || k == "停止") {
        basic = {};
        response.clear();
        status = "已停止";
      } else if (k == "删除") {
        if (!response.empty())
          response.pop_back();
      } else if (k == "确认") {
        try {
          basic.supply(response);
          response.clear();
          tick();
        } catch (const exception &) {
          status = "请重新输入";
          response.clear();
        }
      } else if (k.size() == 1 && response.size() < 16)
        response += k;
      return;
    }
    if (page == Program && k == "文件" && !basic.running && !guide) {
      switchProgram();
      return;
    }
    if (basic.running) {
      if (k == "停止" || k == "返回") {
        basic.running = false;
        status = "已停止";
      }
      return;
    }
    if (page == Program && k == "讲解") {
      guide = true;
      return;
    }
    if (guide) {
      guide = false;
      return;
    }
    if (page == Program && k != "示例")
      confirm = false;
    if (k == "返回") {
      if (page == Home) {
        active = false;
        return;
      }
      if (page == Editor && dirty && !save(slot, input))
        return;
      if (page == Program && dirty) {
        if (status != "再按返回放弃修改") {
          status = "再按返回放弃修改";
          return;
        }
      }
      if (page == Search) {
        page = library;
        buttons.clear();
        return;
      }
      open(page == Editor ? Notes : Home);
      return;
    }
    if (page == Home) {
      for (int i : {1, 2, 3, 4, 5, 7})
        if (k == titles[i])
          open(Page(i));
      return;
    }
    if (page == Notes && k == "搜索") {
      library = Notes;
      query.clear();
      open(Search);
      return;
    }
    if (page == Notes) {
      if (k == "删除笔记") {
        confirm = true;
        return;
      }
      if (k == "确认删除") {
        if (save(slot, ""))
          confirm = false;
        return;
      }
      confirm = false;
      if (k == "编辑")
        open(Editor);
      else if (k == "新建") {
        for (int i = 0; i < 12; i++)
          if (notes[i].empty()) {
            slot = i;
            open(Editor);
            return;
          }
        status = "笔记已满";
      } else if (k[0] == '#') {
        slot = stoi(k.substr(1));
        status.clear();
      }
      return;
    }
    if (page == Poem || page == Saying) {
      if (k == "翻页") {
        leaf = (leaf + 1) % max(1, int((pages().size() + 4) / 5));
        return;
      }
      if (k == "译注" || k == "原文") {
        explain = !explain;
        hidden = false;
        leaf = 0;
        return;
      }
      if (k == "下一条" || k == "上一条") {
        leaf = 0;
        explain = false;
      }
      if (k == "搜索") {
        open(Search);
        return;
      }
      if (k == "全部") {
        query.clear();
        filter();
      }
      if (k == "遮挡" || k == "揭晓")
        hidden = !hidden;
      if (!hits.empty() && (k == "下一条" || k == "上一条"))
        idx = (idx + int(hits.size()) + (k == "下一条" ? 1 : -1)) %
              int(hits.size());
      return;
    }
    if (page == Program && k != "运行" && k != "保存" && k != "示例")
      basic = {};
    if (k == "删除") {
      if (!py.empty()) {
        py.pop_back();
        match();
      } else if (cursor) {
        auto p = prev();
        input.erase(p, cursor - p);
        cursor = p;
        dirty = true;
      }
      status.clear();
      return;
    }
    if (k == "清空") {
      input.clear();
      cursor = 0;
      clearPy();
      dirty = true;
      status.clear();
      return;
    }
    if (page == Calc || page == Units) {
      auto &u = groups[g].units;
      if (k == "扩展" || k == "常用") {
        advanced = !advanced;
        return;
      }
      if (k == "历史") {
        if (history.empty()) {
          status = "暂无记录";
          return;
        }
        historyPos = (historyPos + 1) % history.size();
        input = history[historyPos];
        cursor = input.size();
        status = "已调出";
        return;
      }
      if (k == "MR") {
        put("(" + number(memory) + ")");
        return;
      }
      if (k == "MC") {
        memory = 0;
        status = "M = 0";
        return;
      }
      if (k == "M+" || k == "M-") {
        try {
          double x =
              memory + (k == "M+" ? 1 : -1) * Expr{input, 0, {}, deg}.eval();
          status = "M = " + number(x);
          memory = x;
        } catch (const exception &e) {
          status = e.what();
        }
        return;
      }
      if (k == "计算" || k == "换算") {
        try {
          double x = Expr{input, 0, {}, deg}.eval();
          status = number(page == Calc ? x : convert(g, a, b, x));
          if (page == Calc) {
            history.insert(history.begin(), input);
            if (history.size() > 20)
              history.pop_back();
            historyPos = history.size() - 1;
          }
        } catch (const exception &e) {
          status = e.what();
        }
        return;
      }
      status.clear();
      if (k == "DEG" || k == "RAD")
        deg = !deg;
      else if (k == "类别") {
        g = (g + 1) % groups.size();
        a = 0;
        b = 1;
      } else if (k == "互换")
        swap(a, b);
      else if (k == "原单位")
        a = (a + 1) % u.size();
      else if (k == "目标")
        b = (b + 1) % u.size();
      else
        put(k);
      return;
    }
    if (k == "检索") {
      if (!py.empty()) {
        status = "请先选字";
        return;
      }
      if (library == Notes) {
        for (int j = 1; j <= 12; j++) {
          int i = (slot + j) % 12;
          if (!notes[i].empty() && notes[i].find(input) != string::npos) {
            slot = i;
            open(Notes);
            status = "已定位";
            return;
          }
        }
        status = "没有匹配笔记";
        return;
      }
      query = input;
      filter();
      page = library;
      buttons.clear();
      return;
    }
    if (k == "保存") {
      if (!py.empty()) {
        status = "请先选字";
        return;
      }
      save(page == Editor ? slot : -1, input);
      return;
    }
    if (k == "运行") {
      basic = {};
      try {
        basic.start(input);
        tick();
      } catch (const exception &e) {
        status = e.what();
      }
      return;
    }
    if (k == "示例") {
      if (dirty && !confirm) {
        confirm = true;
        status = "再点示例替换当前内容";
        return;
      }
      example = (example + 1) % examples.size();
      input = examples[example];
      cursor = input.size();
      dirty = true;
      confirm = false;
      status = "示例 " + to_string(example + 1);
      basic = {};
      return;
    }
    confirm = false;
    if (k == "键盘") {
      keyboard = page == Program ? (keyboard == 3   ? 1
                                    : keyboard == 1 ? 2
                                                    : 3)
                                 : (keyboard + 1) % 3;
      clearPy();
      return;
    }
    if (k == "左") {
      cursor = prev();
      return;
    }
    if (k == "右") {
      cursor = next();
      return;
    }
    if (k == "换行") {
      put("\n");
      return;
    }
    if (k == "空格") {
      put(" ");
      return;
    }
    if (k == "换页") {
      offset = offset + 5 < int(candidates.size()) ? offset + 5 : 0;
      return;
    }
    if (keyboard == 0 && k.size() == 1 && isalpha((unsigned char)k[0])) {
      if (py.size() < 7)
        py += k;
      match();
      return;
    }
    put(k);
    clearPy();
  }
  void touch(int x, int y) {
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
    auto gold = gLight ? gAccent.dark : gAccent.band;
    auto line = [&](string s, int y, int n, bool hi = false) {
      if (!s.empty())
        label(t, wrap(s, 540 / n).front(), 320, y, n, hi ? gold : C_INK);
    };
    auto row = [&](vector<string> keys, int y, int h, int hot = -1) {
      int w = 604 / keys.size();
      int i = 0;
      for (auto k : keys) {
        int x = 18 + i * w;
        bool hi = i == hot;
        c.box(x + 3, y, w - 6, h, cardStyle(hi));
        string show =
            k[0] == '#' ? "笔记 " + to_string(stoi(k.substr(1)) + 1) : k;
        label(c, show, x + w / 2, y + h / 2 - 11, keys.size() > 7 ? 20 : 22,
              hi ? gold : C_INK);
        buttons.push_back({x + 3, y, w - 6, h, k});
        i++;
      }
    };
    auto letters = [&](string s, int y) {
      vector<string> v;
      for (char ch : s)
        v.emplace_back(1, ch);
      row(v, y, 54);
    };
    t.text("BANANA / STUDY", 24, 22, 25, gold, true);
    label(t,
          page == Program ? "BASIC " + to_string(programSlot + 1) + "/6"
                          : titles[page],
          520, 22, 24, C_INK);
    t.box(20, 65, 600, 390, sheetStyle());
    t.box(35, 80, 570, 360, cardStyle(false));
    label(c,
          page == Search || page == Editor || page == Program
              ? (keyboard == 0   ? "拼音 " + py
                 : keyboard == 1 ? "ABC"
                 : keyboard == 2 ? "123"
                                 : "BASIC")
              : titles[page],
          320, 18, 24, gold);
    if (guide) {
      const string help[][4] = {
          {"输出文字", "每行开头先写行号", "PRINT 显示引号中的内容",
           "把 HELLO 改为自己的名字"},
          {"循环求平方", "LET 给变量赋值", "IF 条件成立就跳转到指定行",
           "把上限改为 11，观察平方数"},
          {"使用函数", "SIN 的参数是角度", "SQRT 求非负数的平方根",
           "试算 90 度和 144 的平方根"},
          {"累加求和", "S 保存目前的和，I 是加数", "条件不成立就继续向下执行",
           "把 11 改成 101，求和到一百"}};
      for (int i = 0; i < 4; i++)
        line(help[example][i], 120 + i * 72, i ? 22 : 32, !i);
      row({"返回"}, 152, 142, 0);
      return;
    }
    if (page == Home) {
      line("学习工具", 143, 44, true);
      line("计算与换算", 229, 25);
      line("古诗词与歇后语", 279, 25);
      line("笔记与编程", 329, 25);
      row({titles[1], titles[2]}, 64, 92, 0);
      row({titles[3], titles[4]}, 166, 92);
      row({titles[5], titles[7]}, 268, 92);
      row({"返回"}, 374, 78);
      return;
    }
    if (page == Calc || page == Units) {
      bool calc = page == Calc;
      auto &group = desk::groups[g];
      line(calc ? (deg ? "角度制 DEG" : "弧度制 RAD")
                : group.name + "   " + group.units[a].name + "  →  " +
                      group.units[b].name,
           115, 24, true);
      auto lines = wrap(input + "_", 28);
      int start = max(0, int(lines.size()) - 3);
      for (int i = start; i < int(lines.size()); i++)
        line(lines[i], 182 + 34 * (i - start), 19);
      line(status, 327, 25, true);
      if (calc && advanced) {
        row({"ASIN(", "ACOS(", "ATAN(", "!", "历史"}, 58, 57);
        row({"MC", "MR", "M+", "M-", ")", "常用"}, 124, 57);
      } else if (calc) {
        row({"SIN(", "COS(", "TAN(", "SQRT(", "LOG(", "LN("}, 58, 57);
        row({"PI", "(", ")", "ABS(", deg ? "DEG" : "RAD", "扩展"}, 124, 57);
      } else {
        row({"类别", "原单位", "目标", "互换"}, 58, 57);
        row({"(", "00", ")", "PI"}, 124, 57);
      }
      row({"7", "8", "9", "/", "清空"}, 190, 57);
      row({"4", "5", "6", "*", "删除"}, 256, 57);
      row({"1", "2", "3", "-", "返回"}, 322, 57);
      row({"0", ".", "+", "^", calc ? "计算" : "换算"}, 388, 65, 4);
      return;
    }
    if (page == Poem || page == Saying) {
      if (hits.empty())
        line("没有匹配条目", 218, 28);
      else {
        auto &r = book()[hits[idx]];
        auto rows = pages();
        auto titleParts = wrap(r.title, 27);
        if (titleParts.size() > 1) {
          line(titleParts[0], 92, 19, true);
          line(titleParts[1], 115, 19, true);
        } else
          line(r.title, 98, r.title.size() > 54 ? 18 : 25, true);
        line(hidden && page == Saying ? "？" : r.author, 144, 21);
        if (hidden)
          line("试着背一背", 261, 28, true);
        else
          for (int j = 0; j < 5 && leaf * 5 + j < int(rows.size()); j++)
            line(rows[leaf * 5 + j], 193 + j * 36, 23);
        line(to_string(idx + 1) + " / " + to_string(hits.size()) + "     页 " +
                 to_string(leaf + 1) + " / " + to_string((rows.size() + 4) / 5),
             389, 21);
      }
      row({"上一条", "下一条"}, 69, 92);
      vector<string> actions = {hidden ? "揭晓" : "遮挡", "翻页"};
      if (page == Poem && !hits.empty() && intro.count(book()[hits[idx]].body))
        actions.push_back(explain ? "原文" : "译注");
      row(actions, 173, 88, 0);
      row({"搜索", "全部"}, 273, 88);
      row({"返回"}, 375, 77);
      return;
    }
    if (page == Notes) {
      auto title = notes[slot].substr(0, notes[slot].find('\n'));
      line("笔记 " + to_string(slot + 1) + "  " + title, 110, 23, true);
      string preview = notes[slot];
      replace(preview.begin(), preview.end(), '\n', ' ');
      auto v = wrap(preview.empty() ? "空白笔记" : preview, 21);
      for (int i = 0; i < min(5, int(v.size())); i++)
        line(v[i], 170 + i * 36, 24);
      line(status, 370, 21, true);
      for (int j = 0; j < 4; j++) {
        vector<string> keys;
        for (int i = 0; i < 3; i++)
          keys.push_back("#" + to_string(j * 3 + i));
        row(keys, 60 + 66 * j, 58, slot - 3 * j);
      }
      row({"新建", "编辑", "搜索", confirm ? "确认删除" : "删除笔记"}, 325, 60,
          1);
      row({"返回"}, 394, 60);
      return;
    }
    bool prog = page == Program;
    vector<string> view;
    string s = input.substr(0, cursor) + "|" + input.substr(cursor);
    istringstream in(s);
    int current = 0;
    for (string l; getline(in, l);) {
      if (l.empty())
        l = " ";
      for (auto &part : wrap(l, prog ? 29 : 24)) {
        if (part.find('|') != string::npos)
          current = view.size();
        view.push_back(part);
      }
    }
    bool output = prog && !basic.output.empty();
    int count = output ? 4 : 8, first = max(0, current - count + 1);
    for (int i = first; i < min(first + count, int(view.size())); i++)
      line(view[i], 100 + (i - first) * 35, prog ? 18 : 22, i == current);
    if (output) {
      int j = max(0, int(basic.output.size()) - 4);
      for (int y = 248; j < int(basic.output.size()); j++, y += 32)
        line(basic.output[j], y, 20, true);
    }
    line(status, 392, 19, true);
    if (!basic.waiting.empty()) {
      t.box(47, 343, 546, 39, cardStyle(false));
      line("INPUT " + basic.waiting + "  " + response + "_", 348, 23, true);
      row({"7", "8", "9"}, 70, 68);
      row({"4", "5", "6"}, 147, 68);
      row({"1", "2", "3"}, 224, 68);
      row({"-", "0", "."}, 301, 68);
      row({"停止", "删除", "确认"}, 378, 68, 2);
      return;
    }
    if (basic.running) {
      row({"停止"}, 143, 154, 0);
      return;
    }
    if (keyboard == 0 && !py.empty()) {
      vector<string> v;
      for (int i = offset; i < min(offset + 5, int(candidates.size())); i++)
        v.push_back(candidates[i]);
      v.push_back("换页");
      row(v, 54, 53, 0);
    } else if (prog)
      row({"文件", "示例", "讲解", "保存", "清空"}, 54, 53, 1);
    else
      row({"清空", page == Search ? "检索" : "保存"}, 54, 53, 1);
    if (keyboard == 3) {
      row({"LET ", "PRINT ", "IF ", " THEN ", "INPUT "}, 117, 54);
      row({"GOTO ", "END", "FOR ", " TO ", "NEXT ", " STEP "}, 180, 54);
      letters("0123456789", 243);
    } else if (keyboard == 2) {
      letters("1234567890", 117);
      letters("+-*/^.=<>", 180);
      row({"(", ")", "\"", "，", "。", "？", "！"}, 243, 54);
    } else {
      letters(keyboard ? "QWERTYUIOP" : "qwertyuiop", 117);
      letters(keyboard ? "ASDFGHJKL" : "asdfghjkl", 180);
      letters(keyboard ? "ZXCVBNM" : "zxcvbnm", 243);
    }
    row({"左", "右", "空格", "换行", "删除"}, 307, 61);
    row({"返回", "键盘",
         page == Search ? "检索"
         : prog         ? "运行"
                        : "保存"},
        380, 73, 2);
  }
} toolbox;
