{
  app = App();
  progress = Progress();
  progress.path = "training-test.txt";
  app.onKey(Key::R);
  assert(training.active);
  assert(training.single.size() == 3500);
  training.start(Training::Write);
  training.act("跳百字");
  assert(training.cn == 100);
  Progress position;
  position.load(progress.path);
  assert(position.singleIndex == 100);
  progress.singleIndex = 0;
  training.start(Training::Menu);
  for (auto &r : chinese.decks[7])
    assert(r.length > 500 && chinese.paths.count(r.chars.front()));

  shot("training");
  training.start(Training::Listen);
  assert(training.audio.model.size() > 1000);
  training.act("收藏");
  training.act("x");
  training.act("提交");
  assert(progress.cards.at("听写|" + training.word).error);
  shot("dictation");
  training.act("重试");
  for (char ch : training.word)
    training.act(string(1, ch));
  training.act("提交");
  assert(progress.cards.at("听写|" + training.word).stage == 1);
  Progress restored;
  restored.load(progress.path);
  assert(restored.cards.at(training.word).star);
  Progress schedule;
  schedule.answer("book", "书", false, 100);
  assert(schedule.cards["book"].due == 700);
  for (int i = 0; i < 4; i++)
    schedule.assess("book", true, 600);
  assert(schedule.cards["book"].error && schedule.cards["book"].stage == 0);
  assert(schedule.days[schedule.today()].attempts == 1);
  schedule.answer("book", "书", true, 700);
  assert(schedule.cards["book"].due == 87100);
  schedule.answer("book", "书", true, 87100);
  schedule.answer("book", "书", true, 259900);
  assert(!schedule.cards["book"].error);
  training.start(Training::Repeat);
  training.act("示范");
  while (training.audio.player.valid()) {
    training.audio.tick();
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
  }
  assert(training.audio.status == "Playback complete");
  assert(!PracticeAudio::quality(Samples(4000, 0)).empty());
  assert(!PracticeAudio::quality(Samples(4000, -32768)).empty());
  training.audio.take.resize(16000);
  for (int i = 0; i < 16000; i++)
    training.audio.take[i] = 4000 * sin(i * 0.075);
  training.audio.finish();
  assert(training.audio.warning.empty());
  assert(Training::tone(training.audio.user) == 1);
  shot("repeat");
  training.start(Training::Write);
  training.pen.ink = training.strokes();
  training.pen.ink.pop_back();
  assert(training.writingScore() < 100);
  assert(training.correction().find("未写") != string::npos);
  training.pen.ink = training.strokes();
  training.pen.ink.front().clear();
  assert(training.correction().find("起笔") != string::npos);
  training.pen.ink = training.strokes();
  assert(training.writingScore() == 100 && training.structure() == 100);
  for (auto &stroke : training.pen.ink)
    for (auto &point : stroke)
      point.x /= 2;
  assert(training.structure() < 100);
  training.pen.ink = training.strokes();
  training.act("提交");
  shot("writing-score");
  training.act("笔顺");
  assert(training.pen.animation);
  training.act("跟写");
  assert(training.pen.guide && training.pen.ink.empty());
  training.pen.pen = {{0, 0}};
  training.touch(0, 0, true);
  assert(training.pen.ink.empty());
  training.pen.pen = training.strokes().front();
  training.touch(0, 0, true);
  assert(training.pen.ink.size() == 1);
  training.act("提交");
  assert(!training.shown);
  shot("guided-retry");
  training.act("重试");
  assert(!training.pen.guide && training.pen.ink.empty());
  training.start(Training::Typing);
  for (char ch : training.lesson().plain)
    training.act(string(1, ch));
  assert(!training.candidates.empty());
  shot("typing-cn");
  training.act(training.word);
  assert(training.shown);
  training.act("词句");
  for (char c : training.lesson().plain)
    training.act(string(1, c));
  training.act("提交");
  assert(training.correctCount == 1);
  shot("phrase");
  training.act("单字");
  training.start(Training::Errors);
  assert(training.kind() == "听写");
  app.retryQuestion();
  assert(training.mode == Training::Listen);
  Contour testTone{};
  for (int i = 0; i < 96; i++)
    testTone[i] = 120 + i;
  assert(Training::tone(testTone) == 2);
  reverse(testTone.begin(), testTone.end());
  assert(Training::tone(testTone) == 4);
  testTone.fill(0);
  assert(Training::tone(testTone) == 0);
  testTone.fill(190);
  assert(Training::tone(testTone) == 1);
  for (int i = 32; i < 64; i++)
    testTone[i] = 120;
  assert(Training::tone(testTone) == 3);
  training.start(Training::Tone);
  shot("tone-check");
  training.start(Training::Errors);
  assert(!training.list.empty());
  training.act("翻面");
  shot("errors");
  training.start(Training::Stats);
  shot("stats");
  training.act("切换");
  shot("categories");
  training.act("切换");
  shot("trend");
  training.start(Training::Typing);
  training.articleId = 0;
  training.act("文章");
  for (char ch : string("chuang"))
    training.act(string(1, ch));
  assert(training.word == "床" &&
         find(training.candidates.begin(), training.candidates.end(), "床") !=
             training.candidates.end());
  shot("article");
  training.act("床");
  assert(training.typed == 1);
  training.act("返回");
  training.start(Training::Tone);
  training.act("多音节");
  assert(training.lesson().tones.size() == 2);
  testTone.fill(160);
  assert(Training::toneParts(testTone, "11") == "11");
  shot("multi");
  training.act("单音节");
  training.start(Training::Stars);
  training.act("批量");
  training.act("设易混");
  assert(progress.groups[training.word] == 2);
  training.act("分组");
  shot("groups");
  training.act("专项");
  training.retry = false;
  app.beginReview();
  assert(app.reviewing() && training.mode == Training::Listen);
  app.onKey(Key::B);
  assert(!app.reviewing());
  progress.cards.clear();
  progress.answer("口算|2 + 3", "5", false);
  progress.answer("口算|3 + 3", "6", false);
  training.start(Training::Errors);
  app.beginReview();
  for (string k : {"5", "6"}) {
    app.act(k);
    app.act("确认");
    app.afterInput();
    assert(app.returnAt && progress.passed);
    app.advance(true);
  }
  assert(!app.reviewing() && training.mode == Training::Errors);
  training.start(Training::Stats);
  training.act("返回");
  training.act("返回");
  remove(progress.path.c_str());
  progress = Progress();
}
