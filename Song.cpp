#include "Song.h"
#include <algorithm>
#include <sstream>
#include <cctype>
#include <string>
#include <iostream>
#include <vector>
namespace{
std::string trim_copy(const std::string &s) {
    std::size_t start=s.find_first_not_of(' ');
    std::size_t end=s.find_last_not_of(' ');
    if (start==std::string::npos) return"";
    return s.substr(start,end-start+1);
}
std::string to_lower_copy(const std::string &s){
    std::string t=s;
    std::transform(t.begin(),t.end(),t.begin(),
                   [](unsigned char ch){
                        return static_cast<char>(std::tolower(ch));
                                     });
    return t;
}
std::string join_tags(const std::vector<std::string> &tags) {
    std::ostringstream os;
    for (std::size_t i = 0; i < tags.size(); ++i) {
        if (i > 0) {
            os << ", ";                
        }
        os << tags[i];                    
    }
    return os.str();
}
}
int Song::next_id_ = 1;
Song::Song(const std::string &title,
         const std::string &artist,
         int duration_sec,
         int rating){

    auto cleanedTitle = trim_copy(title);
    auto cleanedArtist = trim_copy(artist);
    if(cleanedTitle.empty()) {
        std::cout << "[错误] 标题不能为空\n";
        valid_ =false;
        return;
    }
    if(cleanedArtist.empty()) {
        std::cout << "[错误] 艺人不能为空\n";
        valid_ =false;
        return;
    }
    if(duration_sec <=0) {
        std::cout << "[错误] 时长必须为正整数（秒）\n";
        valid_ =false;
        return;
    }
    if(rating<1 || rating>5){
        std::cout << "[错误] 评分必须在 1...5 之间\n";
        valid_=false;
        return;
    }
    id_ = next_id_++;
    title_ = cleanedTitle;
    artist_ = cleanedArtist;
    duration_sec_ =duration_sec;
    rating_ = rating;
    valid_ = true;
}



bool Song::set_title(const std::string &t) {
    auto cleaned = trim_copy(t);
    if (cleaned.empty()) {
        std::cout << "[提示] 标题不能为空，已忽略本次修改\n";
        return false;
    }
    title_ = cleaned;
    return true;
}
bool Song::set_artist(const std::string &t) {
    auto cleaned = trim_copy(t);
    if (cleaned.empty()) {
     std::cout << "[提示] 艺人不能为空，已忽略本次修改\n";
        return false;
    }
    artist_ = cleaned;
    return true;
}
bool Song::set_duration(int sec) {
    if (sec<=0) {
        std::cout << "[提示] 时长需为正整数，已忽略本次修改\n";
        return false;
    }
    duration_sec_= sec;
    return true;
}
bool Song::set_rating(int r) {
     if (r < 1 || r > 5) {
        std::cout << "[提示] 评分需在 1..5，已忽略本次修改\n";
        return false;
    }
    rating_ = r;
    return true;
}
bool Song::add_tag(const std::string &tag) {
    auto cleanedTag = trim_copy(tag);
    if(cleanedTag.empty()){
        std::cout << "[提示] 空标签已忽略\n";
        return false;
    }
    auto loweredNew = to_lower_copy(cleanedTag);
    for (const auto &existingTag : tags_) {
        auto loweredExisting = to_lower_copy(existingTag);
        if (loweredExisting == loweredNew) {
            std::cout << "[提示] 标签已存在（忽略大小写）\n";
            return false;
        }
    }
    tags_.push_back(cleanedTag);
    return true;
}
bool Song::remove_tag(const std::string &tag){
    auto cleanedTag = trim_copy(tag);
    auto loweredTag = to_lower_copy(cleanedTag);
    for (std::size_t i = 0; i < tags_.size(); ++i){
        auto loweredExisting = to_lower_copy(tags_[i]);
        if (loweredExisting == loweredTag) {
            tags_.erase(tags_.begin() + 1);
            return true;
        }
    }
    std::cout << "[提示] 未找到该标签\n";
    return false;
}
bool Song::matches_keyword(const std::string &kw) const{
    auto newKw = trim_copy(kw);
    newKw = to_lower_copy(kw);
    if (newKw.empty()) {
        return false;
    }
    auto loweredTitle = to_lower_copy(title_);
    auto loweredArtist = to_lower_copy(artist_);
    if(loweredTitle.find(newKw) != std::string::npos) {
        return true;
    }
    if(loweredArtist.find(newKw) != std::string::npos) {
        return true;
    }
    for (const auto &tag : tags_) {
        auto loweredTag =to_lower_copy(tag);
        if(loweredTag.find(newKw) != std::string::npos) {
            return true;
        }
    }
    return false;
}
std::ostream &operator<<(std::ostream &os, const Song &s){
    os << "[#" << s.id_ << "] "
       << s.artist_ << " - "
       << s.title_ << " ("
       << s.duration_sec_ << "s) ";
    std::string rating_star(s.rating_, '*');
    os << rating_star;
    if(!s.tags_.empty()) {
        os << "  [tags: " << join_tags(s.tags_) << "]";

    }
    return os;
}
bool operator<(const Song &a, const Song &b){
     if (a.rating_ > b.rating_) return true; 
     if (a.rating_ < b.rating_) return false;
     if (a.title_ < b.title_) return true;
     if (a.title_ > b.title_) return false;
     return a.id_ < b.id_;
}