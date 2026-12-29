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
  map<string, map<string, Day>> categories;
  map<string, int> selfChecks, groups, lapses;
  int singleIndex = 0;
  string lastAnswer;
  bool passed = false;
  void assess(string key, bool known, long long now = time(nullptr)) {
    auto &v = cards.at(key);
    ++selfChecks[today()];
    if (!v.error)
      v.due = now + (known ? 86400 : 600);
    else if (!known)
      v.due = now + 600;
    save();
  }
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
    categories.clear();
    selfChecks.clear();
    groups.clear();
    lapses.clear();
    ifstream f(p);
    string type, key;
    while (f >> type >> quoted(key)) {
      if (type == "P") {
        f >> singleIndex;
      } else if (type == "D") {
        auto &d = days[key];
        f >> d.attempts >> d.right >> d.seconds;
      } else if (type == "S") {
        f >> selfChecks[key];
      } else if (type == "G") {
        f >> groups[key];
      } else if (type == "L") {
        f >> lapses[key];
      } else if (type == "T") {
        string kind;
        f >> quoted(kind);
        auto &d = categories[key][kind];
        f >> d.attempts >> d.right;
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
    for (auto &[k, n] : selfChecks)
      f << "S " << quoted(k) << " " << n << "\n";
    for (auto &[k, n] : groups)
      f << "G " << quoted(k) << " " << n << "\n";
    for (auto &[k, n] : lapses)
      f << "L " << quoted(k) << " " << n << "\n";
    for (auto &[date, items] : categories)
      for (auto &[k, d] : items)
        f << "T " << quoted(date) << " " << quoted(k) << " " << d.attempts
          << " " << d.right << "\n";
    f << "P " << quoted(string("single")) << " " << singleIndex << "\n";
    f.close();
    failed = !f || rename((path + ".tmp").c_str(), path.c_str());
  }
  void interact() {
    auto t = nowMs();
    if (last && t > last) {
      remainder += min(60000LL, t - last);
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
    lastAnswer = k;
    passed = correct;
    auto &sub = categories[today()][k.find('|') == string::npos
                                        ? "其他"
                                        : k.substr(0, k.find('|'))];
    sub.attempts++;
    sub.right += correct;
    day.attempts++;
    day.right += correct;
    {
      auto &v = cards[k];
      v.hint = hint;
      static constexpr int intervals[] = {1, 2, 4, 7, 15, 30};
      if (correct) {
        v.stage = clamp(v.stage + 1, 1, 6);
        auto it = lapses.find(k);
        int penalty = it == lapses.end() ? 0 : min(3, it->second / 2);
        v.due =
            now + 86400LL * max(1, intervals[v.stage - 1] * (4 - penalty) / 4);
        if (v.stage >= 3)
          v.error = false;
      } else {
        ++lapses[k];
        v.stage = 0;
        v.error = true;
        v.due = now + 600;
      }
    }
    save();
  }
} progress;
