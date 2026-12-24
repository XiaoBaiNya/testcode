/**
 * @Author: XiaoBaiNya
 * @Created: 2026-12-22 17:30:34
 * @Encoding: utf-8
 * @Indent: 2 spaces
 */

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct Index {
  size_t start;
  size_t end;
  Index(int s, int e) : start(s), end(e) {}
};
class Text {
private:
  std::string text;
  std::unordered_map<char, std::vector<int>> Positions;
  void Initialization() {
    for (size_t i = 0; i < text.size(); ++i) {
      Positions[text[i]].push_back(i);
    }
  }

public:
  Text(const std::string &t) : text(t) { Initialization(); }
  void Set(const std::string &text) {
    this->text = text;
    Positions.clear();
    Initialization();
  }
  std::vector<Index> Search(const std::string &tartget_text) {
    if (tartget_text.empty()) {
      return {};
    }
    std::string unique_text;
    std::unordered_set<char> hash;
    for (const auto &ch : tartget_text) {
      if (hash.insert(ch).second) {
        unique_text += ch;
      }
    }
    char min_char;
    size_t min = SIZE_MAX;
    for (const auto &ch : unique_text) {
      auto it = Positions.find(ch);
      if (it == Positions.end()) {
        return {};
      }
      if (it->second.size() < min) {
        min = it->second.size();
        min_char = ch;
      }
    }
    size_t hit = 0;
    for (size_t i = 0; i < tartget_text.size(); ++i) {
      if (tartget_text[i] == min_char) {
        hit = i;
        break;
      }
    }
    std::vector<Index> result;
    for (size_t i = 0; i < min; ++i) {
      size_t pos = Positions[min_char][i];
      int start = pos - hit;
      if (start < 0 || start + tartget_text.size() > text.size()) {
        continue;
      }
      bool match = true;
      for (size_t j = 0; j < tartget_text.size(); ++j) {
        if (tartget_text[j] != text[j + start]) {
          match = false;
          break;
        }
      }
      if (match) {
        result.push_back(Index(start, start + tartget_text.size() - 1));
      }
    }
    return result;
  }
};
int main() {
  std::string a = "001122334455660112";
  std::string b = "0112";
  Text s(a);
  for (const auto &it : s.Search(b)) {
    std::cout << it.start << " " << it.end << std::endl;
  }
  s.Set("");
  for (const auto &it : s.Search("660")) {
    std::cout << it.start << " " << it.end << std::endl;
  }
}
