#include "services/TextFiles.h"
#include "services/UserManager.h"
#include "services/FileManager.h"
#include "services/PostManager.h"
#include "services/ProfileSummary.h"
#include "core/TextParser.h"
#include "models/Account.h"
#include <fstream>
#include <string>

//one line per account made with operator<<
bool writeUsersIndex(const UserManager& users) {
    std::ofstream out(FileManager::dataPath("users_index.txt"));
    if (!out) {
        return false;
    }
    for (int i = 0; i < users.getCount(); i++) {out << *users.getAt(i) << "\n";}
    return true;
}

bool saveTheme(bool dark) {
    std::ofstream out(FileManager::dataPath("config.txt"));
    if (!out) {
        return false;
    }
    if (dark) {
        out << "theme=dark\n";
    } else {
        out << "theme=light\n";
    }
    return true;
}

//returns true when the saved theme is dark and false for any other case
bool loadTheme() {
    std::ifstream in(FileManager::dataPath("config.txt"));
    std::string line;
    if (!in) {
        return false;
    }
    std::getline(in, line);
    return line == "theme=dark";
}

bool writeTagsIndex(const PostManager& posts) {
    const int MAX_TAGS = 200;
    std::string names[MAX_TAGS];
    int counts[MAX_TAGS];
    int total = 0;
    for (int i = 0; i < posts.getCount(); i++) {
        Post* post = posts.getAt(i);
        if (post->getGroupId() != 0) {continue;}
        std::string found[TextParser::MAX_FOUND];
        int foundCount = TextParser::findTags(post->getCaption() + " " + post->getEditableText(), found, TextParser::MAX_FOUND);
        for (int f = 0; f < foundCount; f++) {
            int index = -1;
            for (int t = 0; t < total; t++) {
                if (names[t] == found[f]) {
                    index = t;
                }
            }
            if (index == -1 && total < MAX_TAGS) {
                names[total] = found[f];
                counts[total] = 0;
                index = total;
                total++;
            }
            if (index != -1) {
                counts[index]++;
            }
        }
    }
    std::ofstream out(FileManager::dataPath("tags.txt"));
    if (!out) {
        return false;
    }
    for (int i = 0; i < total; i++) {
        out << names[i] << " " << counts[i] << "\n";
    }
    return true;
}

bool exportAccount(const Account& account, const PostManager& posts, int followers, int following) {
    std::ofstream out(FileManager::dataPath("export_" + account.getUsername() + ".txt"));
    if (!out) {
        return false;
    }
    ProfileSummary summary(account, posts.countByAuthor(account.getId()), followers, following);
    out << summary;
    return true;
}
