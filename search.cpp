/**
 * @Author: XiaoBaiNya
 * @Created: 2026-12-22 17:30:34
 * @Encoding: utf-8
 * @Indent: 2 spaces
 */

#include <cstdint>
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct Index {
  int start;
  int end;
  Index(int s, int e) : start(s), end(e) {}
};
class Target_Text {
private:
  std::string text;
  std::unordered_map<char, std::vector<int>> Arr;

public:
  Target_Text(const std::string &text) {
    this->text = text;
    Initialization();
  }
  void Set(const std::string &text) {
    this->text = text;
    Arr.clear();
    Initialization();
  }
  void Initialization() {
    for (auto i = 0; i < text.size(); ++i) {
      Arr[text[i]].push_back(i);
    }
  }
  std::vector<Index> Search(const std::string &tx) {
    std::string text_deleted;
    std::unordered_set<char> hash;
    for (const auto &ch : tx) {
      if (hash.insert(ch).second) {
        text_deleted += ch;
      }
    }
    char min_char;
    auto min = SIZE_MAX;
    for (const auto &ch : text_deleted) {
      if (Arr[ch].size() < min) {
        min = Arr[ch].size();
        min_char = ch;
      }
    }
    if (min == 0) {
      return std::vector<Index>();
    }
    auto hit = 0;
    for (auto i = 0; i < tx.size(); ++i) {
      if (tx[i] == min_char) {
        hit = i;
        break;
      }
    }
    std::vector<Index> result;
    for (auto i = 0; i < min; ++i) {
      auto pos = Arr[min_char][i];
      auto start = pos - hit;
      if (start < 0 || start + tx.size() > text.size()) {
        continue;
      }
      auto match = true;
      for (auto j = 0; j < tx.size(); ++j) {
        if (tx[j] != text[j + start]) {
          match = false;
          break;
        }
      }
      if (match) {
        result.push_back(Index(start, start + tx.size() - 1));
      }
    }
    return result;
  }
};
int main() {
  std::string a = "001122334455660112";
  std::string b = "0112";
  Target_Text s(a);
  for (const auto &it : s.Search(b)) {
    std::cout << it.start << " " << it.end << std::endl;
  }
  s.Set("");
  for (const auto &it : s.Search("660")) {
    std::cout << it.start << " " << it.end << std::endl;
  }
}
