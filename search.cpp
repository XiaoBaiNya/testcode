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
  std::string Text;
  std::unordered_map<char, std::vector<int>> Arr;

public:
  Target_Text(const std::string &text) {
    this->Text = text;
    Initialization();
  }
  void Initialization() {
    if (Text.empty()) {
      throw std::invalid_argument("母文本为空");
    }
    for (size_t i = 0; i < Text.size(); ++i) {
      Arr[Text[i]].push_back(i);
    }
  }
  std::vector<Index> Search(const std::string &text) {
    std::string text_deleted;
    std::unordered_set<char> hash;
    for (const auto &ch : text) {
      if (hash.insert(ch).second) {
        text_deleted += ch;
      }
    }
    char min_char;
    size_t min = SIZE_MAX;
    for (const auto &ch : text_deleted) {
      if (Arr[ch].size() < min) {
        min = Arr[ch].size();
        min_char = ch;
      }
    }
    if (min == SIZE_MAX) {
      return std::vector<Index>();
    }
    size_t hit = 0;
    for (size_t i = 0; i < text.size(); ++i) {
      if (text[i] == min_char) {
        hit = i;
      }
    }
    std::vector<Index> result;
    for (size_t i = 0; i < min; ++i) {
      size_t pos = Arr[min_char][i];
      int start = pos - hit;
      if (start < 0 || start + text.size() > Text.size()) {
        continue;
      }
      bool match = true;
      for (size_t j = 0; j < text.size(); ++j) {
        if (text[j] != Text[j + start]) {
          match = false;
          break;
        }
      }
      if (match) {
        result.push_back(Index(start, start + text.size() - 1));
      }
    }
    return result;
  }
};
int main() {
  std::string a = "001122334455660112";
  std::string b = "0112";
  Target_Text A(a);
  std::vector<Index> p = A.Search(b);
  for (size_t i = 0; i < p.size(); ++i) {
    std::cout << p[i].start << " " << p[i].end << std::endl;
  }
}
