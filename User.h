#pragma once
#include "strUtils.h"

// ============================================================
// User.h
// Represents a user with a friend list and liked-pages list
// Both are dynamically allocated double-pointer arrays
// ============================================================

#define USER_INIT_CAP 10  // initial capacity for friend/page arrays

class User {
    char* userId;
    char* name;

    char** friendIds;      // dynamic array of friend user IDs
    int    friendCount;
    int    friendCap;

    char** likedPageIds;   // dynamic array of liked page IDs
    int    likedPageCount;
    int    likedPageCap;

    // Doubles the capacity of the friend array
    void growFriends() {
        int newCap = friendCap * 2;
        char** arr = new char* [newCap];
        for (int i = 0; i < friendCount; i++) arr[i] = friendIds[i];
        for (int i = friendCount; i < newCap; i++) arr[i] = nullptr;
        delete[] friendIds;
        friendIds = arr;
        friendCap = newCap;
    }

    // Doubles the capacity of the liked-pages array
    void growPages() {
        int newCap = likedPageCap * 2;
        char** arr = new char* [newCap];
        for (int i = 0; i < likedPageCount; i++) arr[i] = likedPageIds[i];
        for (int i = likedPageCount; i < newCap; i++) arr[i] = nullptr;
        delete[] likedPageIds;
        likedPageIds = arr;
        likedPageCap = newCap;
    }

public:
    User(const char* uid, const char* uname)
        : friendCount(0), friendCap(USER_INIT_CAP),
        likedPageCount(0), likedPageCap(USER_INIT_CAP)
    {
        userId = strCopy(uid);
        name = strCopy(uname);

        // Spec: if no friends/pages these should be null
        friendIds = nullptr;
        likedPageIds = nullptr;
    }

    ~User() {
        delete[] userId;
        delete[] name;

        for (int i = 0; i < friendCount; i++)    delete[] friendIds[i];
        delete[] friendIds;

        for (int i = 0; i < likedPageCount; i++) delete[] likedPageIds[i];
        delete[] likedPageIds;
    }

    // Adds a friend ID (allocates array on first use)
    void addFriend(const char* fid) {
        if (friendIds == nullptr) {
            friendIds = new char* [friendCap];
            for (int i = 0; i < friendCap; i++) friendIds[i] = nullptr;
        }
        if (friendCount == friendCap) growFriends();
        friendIds[friendCount++] = strCopy(fid);
    }

    // Adds a liked page ID (allocates array on first use)
    void addLikedPage(const char* pid) {
        if (likedPageIds == nullptr) {
            likedPageIds = new char* [likedPageCap];
            for (int i = 0; i < likedPageCap; i++) likedPageIds[i] = nullptr;
        }
        if (likedPageCount == likedPageCap) growPages();
        likedPageIds[likedPageCount++] = strCopy(pid);
    }

    // ---- Getters ----
    const char* getId()   const { return userId; }
    const char* getName() const { return name; }

    int getFriendCount()    const { return friendCount; }
    int getLikedPageCount() const { return likedPageCount; }

    const char* getFriendId(int i) const {
        if (!friendIds || i < 0 || i >= friendCount) return nullptr;
        return friendIds[i];
    }

    const char* getLikedPageId(int i) const {
        if (!likedPageIds || i < 0 || i >= likedPageCount) return nullptr;
        return likedPageIds[i];
    }

    // ---- Checks ----
    bool isFriend(const char* uid) const {
        for (int i = 0; i < friendCount; i++)
            if (strMatch(friendIds[i], uid)) return true;
        return false;
    }

    bool hasLikedPage(const char* pid) const {
        for (int i = 0; i < likedPageCount; i++)
            if (strMatch(likedPageIds[i], pid)) return true;
        return false;
    }
};

