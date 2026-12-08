#pragma once

class UserManager;
class PostManager;
class Account;

//small readable files next to the binary ones
bool writeUsersIndex(const UserManager& users);
bool saveTheme(bool dark);
bool loadTheme();

//tags.txt lists every #tag used in public posts with how many posts use it
bool writeTagsIndex(const PostManager& posts);

//writes a readable summary of one account into export_<username>.txt and returns false on failure
bool exportAccount(const Account& account, const PostManager& posts, int followers, int following);
