#pragma once
struct Progress {
  struct Card {
    string hint;
    int stage = 0;
    long long due = 0;
    bool star = false, error = false;
  };
  struct Day {
    int attempts = 0, right = 0, seconds = 0;
  };
  map<string, Card> cards;
  map<string, Day> days;
  string path;
  bool failed = false;
  long long last = 0, remainder = 0;
  string today() {
    time_t now = time(nullptr);
    tm local{};
    localTime(now, &local);
    char d[16];
    strftime(d, sizeof d, "%Y-%m-%d", &local);
    return d;
  }
  void load(string p) {
    path = p;
    cards.clear();
    days.clear();
    ifstream f(p);
    string type, key;
    while (f >> type >> quoted(key)) {
      if (type == "D") {
        auto &d = days[key];
        f >> d.attempts >> d.right >> d.seconds;
      } else if (type == "C") {
        auto &v = cards[key];
        f >> quoted(v.hint) >> v.stage >> v.due >> v.star >> v.error;
      } else
        break;
    }
  }
  void save() {
    if (path.empty())
      return;
    ofstream f(path + ".tmp");
    for (auto &[k, d] : days)
      f << "D " << quoted(k) << " " << d.attempts << " " << d.right << " "
        << d.seconds << "\n";
    for (auto &[k, v] : cards)
      f << "C " << quoted(k) << " " << quoted(v.hint) << " " << v.stage << " "
        << v.due << " " << v.star << " " << v.error << "\n";
    f.close();
    failed = !f || rename((path + ".tmp").c_str(), path.c_str());
  }
  void interact() {
    auto t = nowMs();
    if (last && t - last < 60000) {
      remainder += t - last;
      days[today()].seconds += remainder / 1000;
      remainder %= 1000;
    }
    last = t;
  }
  void star(string k, string h) {
    auto &c = cards[k];
    c.hint = h;
    c.star = !c.star;
    if (!c.star && !c.error && !c.stage)
      cards.erase(k);
    save();
  }
  void answer(string k, string hint, bool correct,
              long long now = time(nullptr)) {
    auto &day = days[today()];
    day.attempts++;
    day.right += correct;
    if (!correct || cards.count(k)) {
      auto &v = cards[k];
      v.hint = hint;
      static constexpr int intervals[] = {1, 2, 4, 7, 15, 30};
      if (correct) {
        v.stage = clamp(v.stage + 1, 1, 6);
        v.due = now + 86400LL * intervals[v.stage - 1];
        if (v.stage >= 3)
          v.error = false;
      } else {
        v.stage = 0;
        v.error = true;
        v.due = now + 600;
      }
    }
    save();
  }
} progress;
