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
  std::vector<Index> Search(const std::string &target_text) {
    if (target_text.empty()) {
      return {};
    }
    std::string unique_chars;
    std::unordered_set<char> visited;
    for (const auto &ch : target_text) {
      if (visited.insert(ch).second) {
        unique_chars += ch;
      }
    }
    char min_char;
    size_t min_count = SIZE_MAX;
    for (const auto &ch : unique_chars) {
      auto it = Positions.find(ch);
      if (it == Positions.end()) {
        return {};
      }
      if (it->second.size() < min_count) {
        min_count = it->second.size();
        min_char = ch;
      }
    }
    size_t offset = 0;
    for (size_t i = 0; i < target_text.size(); ++i) {
      if (target_text[i] == min_char) {
        offset = i;
        break;
      }
    }
    std::vector<Index> result;
    for (size_t i = 0; i < min_count; ++i) {
      size_t pos = Positions[min_char][i];
      if (pos < offset) {
        continue;
      }
      size_t start = pos - offset;
      if (start + target_text.size() > text.size()) {
        continue;
      }
      bool match = true;
      for (size_t j = 0; j < target_text.size(); ++j) {
        if (target_text[j] != text[j + start]) {
          match = false;
          break;
        }
      }
      if (match) {
        result.push_back(Index(start, start + target_text.size() - 1));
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
