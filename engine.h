#pragma once
#include <cmath>
#include <sstream>
#include <iomanip>
#include <map>
#include <vector>
#include <algorithm>
#include <cctype>
#include <stdexcept>
namespace desk {
using namespace std;
inline string number(double x) {
  if (!isfinite(x))
    throw runtime_error("数值超限");
  ostringstream s;
  s << setprecision(10) << x;
  return s.str();
}
struct Expr {
  string s;
  size_t i = 0;
  map<string, double> vars;
  bool degrees = true;
  void space() {
    while (i < s.size() && isspace((unsigned char)s[i]))
      ++i;
  }
  bool eat(char c) {
    space();
    if (i < s.size() && s[i] == c) {
      ++i;
      return true;
    }
    return false;
  }
  string name() {
    space();
    size_t b = i;
    while (i < s.size() && isalpha((unsigned char)s[i]))
      i++;
    return s.substr(b, i - b);
  }
  double atom() {
    if (eat('(')) {
      double x = sum();
      if (!eat(')'))
        throw runtime_error("缺少右括号");
      return x;
    }
    auto n = name();
    constexpr double pi = 3.141592653589793;
    if (n == "PI")
      return pi;
    if (vars.count(n))
      return vars.at(n);
    if (!n.empty()) {
      if (!eat('('))
        throw runtime_error("变量或函数错误");
      double x = sum();
      if (!eat(')'))
        throw runtime_error("缺少右括号");
      double t = degrees ? x * pi / 180 : x;
      double scale = degrees ? 180 / pi : 1;
      if (n == "ASIN" && abs(x) <= 1)
        return asin(x) * scale;
      if (n == "ACOS" && abs(x) <= 1)
        return acos(x) * scale;
      if (n == "ATAN")
        return atan(x) * scale;
      if (n == "SIN")
        return sin(t);
      if (n == "COS")
        return cos(t);
      if (n == "TAN" && abs(cos(t)) > 1e-12)
        return tan(t);
      if (n == "LOG" && x > 0)
        return log10(x);
      if (n == "LN" && x > 0)
        return log(x);
      if (n == "SQRT" && x >= 0)
        return sqrt(x);
      if (n == "ABS")
        return abs(x);
      throw runtime_error("函数或参数错误");
    }
    space();
    char *end = nullptr;
    const char *start = s.c_str() + i;
    double x = strtod(start, &end);
    if (start == end || !isfinite(x))
      throw runtime_error("数字错误");
    i += end - start;
    return x;
  }
  double power() {
    if (eat('-'))
      return -power();
    if (eat('+'))
      return power();
    double x = atom();
    while (eat('!')) {
      if (!isfinite(x) || x < 0 || floor(x) != x || x > 170)
        throw runtime_error("阶乘限整数零到一百七十");
      double p = 1;
      for (int n = 2; n <= int(x); n++)
        p *= n;
      x = p;
    }
    return eat('^') ? pow(x, power()) : x;
  }
  double product() {
    double x = power();
    for (;;) {
      if (eat('*'))
        x *= power();
      else if (eat('/')) {
        double y = power();
        if (!y)
          throw runtime_error("除数不能为零");
        x /= y;
      } else
        return x;
    }
  }
  double sum() {
    double x = product();
    for (;;) {
      if (eat('+'))
        x += product();
      else if (eat('-'))
        x -= product();
      else
        return x;
    }
  }
  double eval() {
    if (s.size() > 180)
      throw runtime_error("表达式过长");
    double x = sum();
    space();
    if (i != s.size() || !isfinite(x))
      throw runtime_error("表达式错误");
    return x;
  }
};
struct Unit {
  string name;
  double scale, offset = 0;
};
struct Group {
  string name;
  vector<Unit> units;
};
const vector<Group> groups = {
    {"长度",
     {{"米", 1},
      {"千米", 1000},
      {"厘米", .01},
      {"毫米", .001},
      {"英寸", .0254},
      {"英尺", .3048},
      {"英里", 1609.344}}},
    {"质量",
     {{"千克", 1}, {"克", .001}, {"吨", 1000}, {"斤", .5}, {"磅", .45359237}}},
    {"温度",
     {{"摄氏度", 1}, {"华氏度", 5. / 9, -32 * 5. / 9}, {"开尔文", 1, -273.15}}},
    {"面积",
     {{"平方米", 1}, {"公顷", 10000}, {"亩", 2000. / 3}, {"平方千米", 1e6}}},
    {"体积",
     {{"升", 1}, {"毫升", .001}, {"立方米", 1000}, {"美制加仑", 3.785411784}}},
    {"速度", {{"米每秒", 1}, {"千米每小时", 1 / 3.6}, {"英里每小时", .44704}}},
    {"时间", {{"秒", 1}, {"分钟", 60}, {"小时", 3600}, {"天", 86400}}}};
inline double convert(int g, int a, int b, double x) {
  auto &u = groups.at(g).units;
  double base = x * u.at(a).scale + u.at(a).offset;
  if (g == 2 && base < -273.15000001)
    throw runtime_error("低于绝对零度");
  return (base - u.at(b).offset) / u.at(b).scale;
}
struct Basic {
  map<int, string> code;
  map<string, double> vars;
  vector<string> output;
  int pc = 0;
  struct Loop {
    string var;
    double limit, step;
    int start, body, end;
  };
  vector<Loop> loops;
  map<int, int> ends;
  string waiting;
  bool running = false;
  void supply(string text) {
    if (waiting.empty())
      return;
    vars[waiting] = Expr{text}.eval();
    waiting.clear();
    running = pc != 0;
  }
  void start(const string &source) {
    *this = Basic{};
    istringstream in(source);
    string line;
    while (getline(in, line)) {
      if (line.empty())
        continue;
      istringstream f(line);
      int n;
      if (!(f >> n) || n < 1 || n > 9999 || code.count(n))
        throw runtime_error("请检查行号");
      getline(f >> ws, code[n]);
    }
    if (code.empty())
      throw runtime_error("程序为空");
    vector<pair<int, string>> nest;
    for (auto &[num, stmt] : code) {
      istringstream f(stmt);
      string op, var;
      f >> op >> var;
      if (op == "FOR")
        nest.emplace_back(num, var.substr(0, 1));
      if (op == "NEXT") {
        if (nest.empty() || (!var.empty() && var != nest.back().second))
          throw runtime_error("NEXT 不匹配 " + to_string(num));
        ends[nest.back().first] = num;
        nest.pop_back();
      }
    }
    if (!nest.empty())
      throw runtime_error("缺少 NEXT " + to_string(nest.back().first));
    pc = code.begin()->first;
    running = true;
  }
  void step() {
    if (!running)
      return;
    auto it = code.find(pc);
    if (it == code.end())
      throw runtime_error("行号不存在");
    auto next = std::next(it);
    int dest = next == code.end() ? 0 : next->first;
    string line = it->second;
    istringstream in(line);
    string op, arg;
    in >> op;
    getline(in >> ws, arg);
    auto val = [&](string s) { return Expr{s, 0, vars}.eval(); };
    if (op == "END" || op == "STOP")
      dest = 0;
    else if (op == "INPUT") {
      if (arg.size() != 1 || arg[0] < 'A' || arg[0] > 'Z')
        throw runtime_error("输入变量错误");
      waiting = arg;
    } else if (op == "FOR") {
      auto eq = arg.find('='), to = arg.find(" TO "), st = arg.find(" STEP ");
      if (to == string::npos || eq >= to || st <= to)
        throw runtime_error("检查循环");
      Expr lhs{arg.substr(0, eq)};
      string n = lhs.name();
      lhs.space();
      if (n.size() != 1 || lhs.i != lhs.s.size())
        throw runtime_error("检查变量");
      double begin = val(arg.substr(eq + 1, to - eq - 1)),
             limit = val(arg.substr(to + 4, st - to - 4)),
             step = st == string::npos ? 1 : val(arg.substr(st + 6));
      if (!step)
        throw runtime_error("步长不能为零");
      while (!loops.empty() && loops.back().start >= pc)
        loops.pop_back();
      vars[n] = begin;
      int end = ends.at(pc);
      if ((begin - limit) * step > 0) {
        auto after = code.upper_bound(end);
        dest = after == code.end() ? 0 : after->first;
      } else
        loops.push_back({n, limit, step, pc, dest, end});
    } else if (op == "NEXT") {
      if (loops.empty() || loops.back().end != pc)
        throw runtime_error("循环未开始");
      auto &l = loops.back();
      auto &x = vars[l.var];
      x += l.step;
      if ((x - l.limit) * l.step <= 0)
        dest = l.body;
      else
        loops.pop_back();
    } else if (op == "PRINT") {
      output.push_back(arg.size() >= 2 && arg.front() == '"' &&
                               arg.back() == '"'
                           ? arg.substr(1, arg.size() - 2)
                           : number(val(arg)));
      if (output.size() > 40)
        output.erase(output.begin());
    } else if (op == "LET") {
      auto eq = arg.find('=');
      if (eq == string::npos)
        throw runtime_error("缺少等号");
      Expr lhs{arg.substr(0, eq)};
      string n = lhs.name();
      lhs.space();
      if (n.size() != 1 || lhs.i != lhs.s.size())
        throw runtime_error("变量用单字母");
      vars[n] = val(arg.substr(eq + 1));
    } else if (op == "GOTO" || op == "IF") {
      bool jump = true;
      if (op == "IF") {
        auto t = arg.find(" THEN "), c = arg.find_first_of("<>=");
        if (t == string::npos || c >= t)
          throw runtime_error("检查条件");
        double a = val(arg.substr(0, c)), b = val(arg.substr(c + 1, t - c - 1));
        jump = arg[c] == '<' ? a < b : arg[c] == '>' ? a > b : a == b;
        arg = arg.substr(t + 6);
      }
      if (jump) {
        double n = val(arg);
        if (n < 1 || n > 9999 || floor(n) != n || !code.count(int(n)))
          throw runtime_error("行号不存在");
        dest = int(n);
      }
    } else if (op != "REM")
      throw runtime_error("未知指令");
    pc = dest;
    running = pc != 0 && waiting.empty();
  }
};
} // namespace desk
