{
  app = App();
  app.onTouch(112, 33);
  assert(toolbox.active);
  auto &d = toolbox;
  shot("tools");
  app.onTouch(100, 100);
  assert(d.page == Toolbox::Calc);
  for (string k : {"SIN(", "3", "0", ")", "+", "2", "^", "3", "计算"})
    d.act(k);
  assert(d.status == "8.5");
  shot("calc");
  d.act("/");
  d.act("0");
  d.act("计算");
  assert(d.status == "除数不能为零");
  d.act("清空");
  d.act("扩展");
  for (string k : {"5", "!", "+", "ASIN(", "1", ")", "计算"})
    d.act(k);
  assert(d.status == "210");
  shot("scientific");
  d.act("M+");
  assert(d.memory == 210);
  d.act("MC");
  d.advanced = false;
  d.open(Toolbox::Units);
  d.g = 2;
  d.input = "100";
  d.act("换算");
  assert(d.status == "212");
  shot("units");
  for (int i = 0; i < int(desk::groups.size()); i++)
    for (int j = 0; j < int(desk::groups[i].units.size()); j++)
      assert(abs(desk::convert(i, j, 0, desk::convert(i, 0, j, 25)) - 25) <
             1e-6);
  d.open(Toolbox::Poem);
  assert(d.hits.size() >= 24);
  shot("poem");
  d.act("译注");
  assert(d.pages().size() > 1);
  shot("annotation");
  d.act("原文");
  assert(d.poems.size() >= 300 && d.sayings.size() >= 1000);
  d.act("搜索");
  d.put("李白");
  d.act("检索");
  assert(d.hits.size() >= 5);
  d.act("遮挡");
  assert(d.hidden);
  d.open(Toolbox::Saying);
  d.act("搜索");
  d.put("二白");
  d.act("检索");
  assert(!d.hits.empty());
  shot("saying");
  assert(hanzi.simpleGloss.count("水") && hanzi.wikiGloss.size() > 30000);
  d.open(Toolbox::Saying);
  d.act("搜索");
  d.put("竹篮");
  d.act("检索");
  assert(d.hits.size() == 1);
  d.open(Toolbox::Notes);
  d.act("新建");
  d.act("s");
  d.act("h");
  d.act("u");
  d.act("i");
  assert(find(d.candidates.begin(), d.candidates.end(), "水") !=
         d.candidates.end());
  d.act("水");
  d.act("换行");
  d.put("今日复习");
  d.act("保存");
  shot("note");
  d.act("返回");
  Toolbox restored;
  assert(restored.load(dir, d.folder));
  assert(restored.notes[d.slot] == "水\n今日复习");
  d.act("搜索");
  d.put("复习");
  d.act("检索");
  assert(d.page == Toolbox::Notes);
  d.act("删除笔记");
  d.act("确认删除");
  assert(d.notes[d.slot].empty());
  d.open(Toolbox::Program);
  d.act("示例");
  d.act("讲解");
  shot("basic-help");
  d.act("返回");
  d.input = d.examples[1];
  d.cursor = d.input.size();
  d.act("运行");
  while (d.tick()) {
  }
  assert(d.basic.output.back() == "25");
  shot("basic");
  for (int i = 0; i < 4; i++) {
    d.input = d.examples[i];
    d.act("运行");
    for (int j = 0; j < 100 && d.tick(); j++) {
    }
    assert(!d.basic.running && !d.basic.output.empty());
  }
  assert(d.basic.output.back() == "55");
  d.act("保存");
  Toolbox check;
  assert(check.load(dir, d.folder) && check.source == d.input);
  d.input = "10 INPUT A\n20 FOR I=1 TO A\n30 PRINT I*I\n40 NEXT I\n50 END";
  d.cursor = d.input.size();
  d.act("运行");
  assert(d.basic.waiting == "A");
  d.act("5");
  shot("basic-input");
  d.act("确认");
  while (d.tick()) {
  }
  assert(d.basic.output.back() == "25");
  d.act("文件");
  assert(d.programSlot == 1);
  d.programSlot = 0;
  d.input = "10 GOTO 10";
  d.act("运行");
  assert(d.basic.running);
  d.act("停止");
  assert(!d.basic.running);
  d.input = "10 LET A=1/0";
  d.act("运行");
  assert(d.status.find("10") != string::npos);
  d.open(Toolbox::Home);
  app.onKey(Key::B);
  assert(!d.active);
}
