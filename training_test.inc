{
  app = App();
  progress = Progress();
  progress.path = "training-test.txt";
  app.onKey(Key::R);
  assert(training.active);
  shot("training");
  training.start(Training::Listen);
  assert(training.audio.model.size() > 1000);
  training.act("收藏");
  training.act("x");
  training.act("提交");
  assert(progress.cards.at(training.word).error);
  shot("dictation");
  training.act("重试");
  for (char ch : training.word)
    training.act(string(1, ch));
  training.act("提交");
  assert(progress.cards.at(training.word).stage == 1);
  Progress restored;
  restored.load(progress.path);
  assert(restored.cards.at(training.word).star);
  Progress schedule;
  schedule.answer("book", "书", false, 100);
  assert(schedule.cards["book"].due == 700);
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
  shot("repeat");
  training.start(Training::Write);
  training.pen.ink = training.strokes();
  training.pen.ink.pop_back();
  assert(training.writingScore() < 100);
  training.pen.ink = training.strokes();
  assert(training.writingScore() == 100);
  training.act("提交");
  shot("writing-score");
  training.start(Training::Typing);
  for (char ch : training.lesson().plain)
    training.act(string(1, ch));
  assert(!training.candidates.empty());
  shot("typing-cn");
  training.act(training.word);
  assert(training.shown);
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
  training.act("返回");
  training.act("返回");
  remove(progress.path.c_str());
  progress = Progress();
}
