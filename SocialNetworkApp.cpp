#include "SocialNetworkApp.h"


// ============================================================
// SocialNetworkApp.cpp
// Full implementation of every method in SocialNetworkApp
// ============================================================

// ============================================================
// Constructor / Destructor
// ============================================================

SocialNetworkApp::SocialNetworkApp()
    : userCount(0), userCap(30),
    pageCount(0), pageCap(20),
    postCount(0), postCap(30),
    currentUser(nullptr), memoryCounter(0)
{
    users = new User * [userCap];
    pages = new Page * [pageCap];
    posts = new Post * [postCap];

    for (int i = 0; i < userCap; i++) users[i] = nullptr;
    for (int i = 0; i < pageCap; i++) pages[i] = nullptr;
    for (int i = 0; i < postCap; i++) posts[i] = nullptr;
}

SocialNetworkApp::~SocialNetworkApp() {
    // Delete all users, pages, posts - app owns these
    for (int i = 0; i < userCount; i++) delete users[i];
    delete[] users;

    for (int i = 0; i < pageCount; i++) delete pages[i];
    delete[] pages;

    for (int i = 0; i < postCount; i++) delete posts[i];
    delete[] posts;
}

// ============================================================
// Lookup Helpers
// ============================================================

User* SocialNetworkApp::findUser(const char* uid) const {
    for (int i = 0; i < userCount; i++)
        if (users[i] && strMatch(users[i]->getId(), uid))
            return users[i];
    return nullptr;
}

Page* SocialNetworkApp::findPage(const char* pid) const {
    for (int i = 0; i < pageCount; i++)
        if (pages[i] && strMatch(pages[i]->getId(), pid))
            return pages[i];
    return nullptr;
}

Post* SocialNetworkApp::findPost(const char* poid) const {
    for (int i = 0; i < postCount; i++)
        if (posts[i] && strMatch(posts[i]->getId(), poid))
            return posts[i];
    return nullptr;
}

// Returns display name for a user ID ("u...") or page ID ("p...")
const char* SocialNetworkApp::getEntityName(const char* id) const {
    if (!id) return "Unknown";
    if (id[0] == 'u') {
        User* u = findUser(id);
        return u ? u->getName() : "Unknown User";
    }
    if (id[0] == 'p') {
        Page* pg = findPage(id);
        return pg ? pg->getName() : "Unknown Page";
    }
    return "Unknown";
}

// ============================================================
// Post Array Management
// ============================================================

void SocialNetworkApp::growPosts() {
    int newCap = postCap * 2;
    Post** arr = new Post * [newCap];
    for (int i = 0; i < postCount; i++) arr[i] = posts[i];
    for (int i = postCount; i < newCap; i++) arr[i] = nullptr;
    delete[] posts;
    posts = arr;
    postCap = newCap;
}

void SocialNetworkApp::addPostToArray(Post* p) {
    if (postCount == postCap) growPosts();
    posts[postCount++] = p;
}

// ============================================================
// Display Helpers
// ============================================================

void SocialNetworkApp::printSeparator() const {
    std::cout << "---------------------------------------------"
        << "---------------------------------------------\n";
}

// Dispatches to the correct typed display function
void SocialNetworkApp::displayPost(Post* p, int context, bool showComments) const {
    if (!p) return;
    if (p->getType() == POST_SIMPLE)
        displaySimplePost(p, context, showComments);
    else if (p->getType() == POST_ACTIVITY)
        displayActivityPost((ActivityPost*)p, context, showComments);
    else if (p->getType() == POST_MEMORY)
        displayMemoryPost((Memory*)p);
}

// Simple post: "--- X shared "text""
void SocialNetworkApp::displaySimplePost(Post* p, int context, bool showComments) const {
    const char* ownerName = getEntityName(p->getOwnerId());
    std::cout << "--- " << ownerName << " shared \"" << p->getText() << "\"";
    if (context != 0) {
        std::cout << " ... (";
        p->getDate().display();
        std::cout << ")";
    }
    std::cout << "\n";
    if (showComments) displayComments(p);
}

// Activity post display differs by context:
//   context 0: no date  (Home view)
//   context 1: date on the text line  (Profile / ViewPost)
//   context 2: date on the header line (Page view)
void SocialNetworkApp::displayActivityPost(ActivityPost* p, int context,
    bool showComments) const {
    const char* ownerName = getEntityName(p->getOwnerId());
    const char* verb = p->getVerb();
    const char* value = p->getActivityValue();

    if (context == 2) {
        // Page view: "--- X is making Y. ... (date)"
        std::cout << "--- " << ownerName << " is " << verb << " " << value << ". ... (";
        p->getDate().display();
        std::cout << ")\n";
        std::cout << " \"" << p->getText() << "\"\n";
    }
    else {
        // Home or Profile: header line has no date
        std::cout << "--- " << ownerName << " is " << verb << " " << value;
        // Type 3 (making) gets a period after the value
        if (p->getActivityType() == 3) std::cout << ".";
        std::cout << "\n";

        if (context == 1) {
            // Profile/ViewPost: date appears after the text
            std::cout << " \"" << p->getText() << "\" ... (";
            p->getDate().display();
            std::cout << ")\n";
        }
        else {
            // Home view: no date
            std::cout << " \"" << p->getText() << "\"\n";
        }
    }

    if (showComments) displayComments(p);
}

// Memory post display:
//   ~~~ X shared a memory ~~~ ...(date)
//   "memoryText"
//    (N Years Ago)
//   --- [original post without comments]
void SocialNetworkApp::displayMemoryPost(Memory* m) const {
    const char* ownerName = getEntityName(m->getOwnerId());
    std::cout << "~~~ " << ownerName << " shared a memory ~~~ ...(";
    m->getDate().display();
    std::cout << ")\n";
    std::cout << "\"" << m->getText() << "\"\n";

    Post* orig = m->getOriginalPost();
    if (orig) {
        int diff = orig->getDate().yearDiff(m->getDate());
        std::cout << " (" << diff;
        if (diff == 1) std::cout << " Year Ago)\n";
        else           std::cout << " Years Ago)\n";

        // Show original post with date but WITHOUT comments
        displayPost(orig, 1, false);
    }
}

// Prints all comments of a post with leading space
void SocialNetworkApp::displayComments(Post* p) const {
    for (int i = 0; i < p->getCommentCount(); i++) {
        Comment* c = p->getComment(i);
        if (!c) continue;
        const char* authorName = getEntityName(c->getAuthorId());
        std::cout << " " << authorName << " wrote: \"" << c->getText() << "\"\n";
    }
}

// ============================================================
// Data Loading
// ============================================================

// Loads Users.txt - format per line:
//   userID  Name Parts...  friendID... -1  pageID... -1
void SocialNetworkApp::loadUsers(const char* filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Error: Cannot open " << filename << "\n";
        return;
    }

    int total;
    file >> total;

    char token[256];
    char nameBuffer[256];

    for (int i = 0; i < total; i++) {
        // Read user ID
        file >> token;
        char* uid = strCopy(token);

        // Build name: keep reading tokens until one starts with u, p, or -
        nameBuffer[0] = '\0';
        bool firstPart = true;
        while (file >> token) {
            if (token[0] == 'u' || token[0] == 'p' || token[0] == '-') break;
            if (!firstPart) {
                int len = strLen(nameBuffer);
                nameBuffer[len] = ' ';
                nameBuffer[len + 1] = '\0';
            }
            int nl = strLen(nameBuffer);
            int tl = strLen(token);
            for (int j = 0; j <= tl; j++) nameBuffer[nl + j] = token[j];
            firstPart = false;
        }

        User* user = new User(uid, nameBuffer);
        delete[] uid;

        // token holds the first friend ID or -1
        if (!strMatch(token, "-1")) {
            do {
                user->addFriend(token);
                file >> token;
            } while (!strMatch(token, "-1"));
        }

        // Read first page ID or -1
        file >> token;
        if (!strMatch(token, "-1")) {
            do {
                user->addLikedPage(token);
                file >> token;
            } while (!strMatch(token, "-1"));
        }

        if (userCount == userCap) {
            int nc = userCap * 2;
            User** arr = new User * [nc];
            for (int j = 0; j < userCount; j++) arr[j] = users[j];
            for (int j = userCount; j < nc; j++)  arr[j] = nullptr;
            delete[] users; users = arr; userCap = nc;
        }
        users[userCount++] = user;
    }
    file.close();
}

// Loads Pages.txt - format per line: pageID  Page Name...
void SocialNetworkApp::loadPages(const char* filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Error: Cannot open " << filename << "\n";
        return;
    }

    int total;
    file >> total;
    file.ignore(1000, '\n'); // move past the count line

    char line[512];
    char pid[64];
    char pname[256];

    for (int i = 0; i < total; i++) {
        file.getline(line, 512);
        trimTrailing(line);
        if (line[0] == '\0') { i--; continue; } // skip blank lines

        // Read page ID (first token)
        int pos = 0;
        pos = readToken(line, pos, pid);
        // Rest of line is the page name
        readRest(line, pos, pname);

        if (pageCount == pageCap) {
            int nc = pageCap * 2;
            Page** arr = new Page * [nc];
            for (int j = 0; j < pageCount; j++) arr[j] = pages[j];
            for (int j = pageCount; j < nc; j++)  arr[j] = nullptr;
            delete[] pages; pages = arr; pageCap = nc;
        }
        pages[pageCount++] = new Page(pid, pname);
    }
    file.close();
}

// Loads Posts.txt
// Each post block (blank-line separated):
//   type postID
//   day month year
//   text line
//   [activityType activityValue]  <- only if type == 2
//   ownerID
//   likedByID... -1
void SocialNetworkApp::loadPosts(const char* filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Error: Cannot open " << filename << "\n";
        return;
    }

    int total;
    file >> total;
    file.ignore(1000, '\n');

    char line[512];
    char postId[64];
    char ownerIdBuf[64];
    char textBuf[512];
    char actVal[256];
    char tokenBuf[128];

    for (int i = 0; i < total; i++) {
        // Skip blank lines before each post block
        do {
            file.getline(line, 512);
            trimTrailing(line);
        } while (file.good() && line[0] == '\0');

        if (!file.good()) break;

        // Line 1: "type postID"
        int pos = 0, type = 0;
        pos = readInt(line, pos, type);
        pos = readToken(line, pos, postId);

        // Line 2: "day month year"
        file.getline(line, 512);
        trimTrailing(line);
        int d = 0, m = 0, y = 0, pos2 = 0;
        pos2 = readInt(line, pos2, d);
        pos2 = readInt(line, pos2, m);
        pos2 = readInt(line, pos2, y);
        Date date(d, m, y);

        // Line 3: post text
        file.getline(textBuf, 512);
        trimTrailing(textBuf);

        // Lines 4+ depend on type
        int  actType = 0;
        actVal[0] = '\0';

        if (type == 2) {
            // Activity post: read activityType then activityValue
            file.getline(line, 512);
            trimTrailing(line);
            int ap = 0;
            ap = readInt(line, ap, actType);
            readRest(line, ap, actVal);
        }

        // Owner ID
        file >> ownerIdBuf;
        file.ignore(1000, '\n');

        // Create the post object
        Post* post = nullptr;
        if (type == 2) {
            post = new ActivityPost(postId, textBuf, date, ownerIdBuf, actType, actVal);
        }
        else {
            post = new Post(postId, textBuf, date, ownerIdBuf, POST_SIMPLE);
        }

        // Liked-by IDs (space-separated, ending with -1)
        file.getline(line, 512);
        trimTrailing(line);
        int lp = 0;
        while (true) {
            lp = readToken(line, lp, tokenBuf);
            if (tokenBuf[0] == '\0') break;
            if (strMatch(tokenBuf, "-1")) break;
            post->addLike(tokenBuf);
        }

        addPostToArray(post);
    }
    file.close();
}

// Loads Comments.txt
// Format per line: commentID  postID  authorID  comment text...
void SocialNetworkApp::loadComments(const char* filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Error: Cannot open " << filename << "\n";
        return;
    }

    int total;
    file >> total;
    file.ignore(1000, '\n');

    char line[512];
    char cid[64], pid[64], aid[64], ctxt[256];

    for (int i = 0; i < total; i++) {
        file.getline(line, 512);
        trimTrailing(line);
        if (line[0] == '\0') { i--; continue; }

        int pos = 0;
        pos = readToken(line, pos, cid);  // comment ID
        pos = readToken(line, pos, pid);  // post ID
        pos = readToken(line, pos, aid);  // author ID
        readRest(line, pos, ctxt);        // comment text (rest of line)

        Post* post = findPost(pid);
        if (post) {
            Comment* c = new Comment(cid, aid, ctxt);
            post->addComment(c);
        }
    }
    file.close();
}

// Public entry point - loads all four data files
void SocialNetworkApp::loadData() {
    loadUsers("Users.txt");
    loadPages("Pages.txt");
    loadPosts("Posts.txt");
    loadComments("Comments.txt");
    std::cout << "Data loaded: "
        << userCount << " users, "
        << pageCount << " pages, "
        << postCount << " posts.\n\n";
}

// ============================================================
// Input Validation Helpers
// ============================================================

// Clears std::cin after failed extraction or leftover input
void SocialNetworkApp::clearInputBuffer() const {
    std::cin.clear();
    std::cin.ignore(10000, '\n');
}

// Reads a single ID token (e.g. "u7", "post1") safely
void SocialNetworkApp::readIdInput(char* dest) const {
    if (!(std::cin >> dest)) {
        clearInputBuffer();
        dest[0] = '\0';
    }
    else {
        clearInputBuffer();
    }
}

// Reads a full line of text safely into dest (maxLen includes null terminator)
void SocialNetworkApp::readLineInput(char* dest, int maxLen) const {
    std::cin.getline(dest, maxLen);
    if (std::cin.fail()) {
        clearInputBuffer();
        dest[0] = '\0';
    }
    trimTrailing(dest);
}

// ============================================================
// Command Handlers
// ============================================================

// Displays the main menu
void SocialNetworkApp::cmdShowMenu() const {
    std::cout << "\n========================================\n";
    std::cout << "       Social Network Application\n";
    std::cout << "========================================\n";
    if (currentUser)
        std::cout << "  Logged in as: " << currentUser->getName() << "\n";
    if (currentDate.getYear() != 0) {
        std::cout << "  System Date: ";
        currentDate.display();
        std::cout << "\n";
    }
    std::cout << "----------------------------------------\n";
    std::cout << "  1.  Set System Date\n";
    std::cout << "  2.  Set Current User\n";
    std::cout << "  3.  View Home\n";
    std::cout << "  4.  View Friend List\n";
    std::cout << "  5.  View Liked Pages\n";
    std::cout << "  6.  Like a Post\n";
    std::cout << "  7.  View Post Liked List\n";
    std::cout << "  8.  Comment on a Post\n";
    std::cout << "  9.  View a Post\n";
    std::cout << "  10. See Your Memories\n";
    std::cout << "  11. Share a Memory\n";
    std::cout << "  12. View Profile\n";
    std::cout << "  13. View a Page\n";
    std::cout << "  14. Exit\n";
    std::cout << "========================================\n";
}

// Command 1: Set System Date
void SocialNetworkApp::cmdSetDate() {
    int d = 0, m = 0, y = 0;
    std::cout << "Enter date (day month year): ";

    if (!(std::cin >> d >> m >> y)) {
        std::cout << "Error: Invalid date input. Please enter three integers.\n";
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (d < 1 || d > 31 || m < 1 || m > 12 || y < 1900) {
        std::cout << "Error: Invalid date values.\n";
        return;
    }

    currentDate.set(d, m, y);
    std::cout << "System Date set to: ";
    currentDate.display();
    std::cout << "\n";
}

// Command 2: Set Current User
void SocialNetworkApp::cmdSetCurrentUser() {
    char uid[64];
    std::cout << "Enter User ID (e.g. u7): ";
    readIdInput(uid);

    if (uid[0] == '\0') {
        std::cout << "Error: No input received.\n";
        return;
    }

    User* u = findUser(uid);
    if (!u) {
        std::cout << "Error: User '" << uid << "' not found.\n";
        return;
    }

    currentUser = u;
    std::cout << u->getName() << " successfully set as Current User.\n";
}

// Checks if current user is set; prints message and returns false if not
static bool requireUser(User* u) {
    if (!u) {
        std::cout << "Error: Please set a current user first (option 2).\n";
        return false;
    }
    return true;
}

// Checks if system date is set
static bool requireDate(const Date& d) {
    if (d.getYear() == 0) {
        std::cout << "Error: Please set the system date first (option 1).\n";
        return false;
    }
    return true;
}

// Command 3: View Home
// Shows posts from friends and liked pages from the last 24 hours
void SocialNetworkApp::cmdViewHome() const {
    if (!requireUser(currentUser) || !requireDate(currentDate)) return;

    printSeparator();
    std::cout << currentUser->getName() << " - Home Page\n";
    printSeparator();

    bool anyPost = false;

    // Posts from friends within last 24 hours
    for (int f = 0; f < currentUser->getFriendCount(); f++) {
        const char* fid = currentUser->getFriendId(f);
        for (int p = 0; p < postCount; p++) {
            Post* post = posts[p];
            if (!post) continue;
            if (!strMatch(post->getOwnerId(), fid)) continue;
            if (!post->getDate().isWithin24Hours(currentDate)) continue;
            displayPost(post, 0, true);
            anyPost = true;
        }
    }

    // Posts from liked pages within last 24 hours
    for (int pg = 0; pg < currentUser->getLikedPageCount(); pg++) {
        const char* pid = currentUser->getLikedPageId(pg);
        for (int p = 0; p < postCount; p++) {
            Post* post = posts[p];
            if (!post) continue;
            if (!strMatch(post->getOwnerId(), pid)) continue;
            if (!post->getDate().isWithin24Hours(currentDate)) continue;
            displayPost(post, 0, true);
            anyPost = true;
        }
    }

    if (!anyPost) std::cout << "No posts in the last 24 hours.\n";
    printSeparator();
}

// Command 4: View Friend List
void SocialNetworkApp::cmdViewFriendList() const {
    if (!requireUser(currentUser)) return;

    printSeparator();
    std::cout << currentUser->getName() << " - Friend List\n";
    printSeparator();

    if (currentUser->getFriendCount() == 0) {
        std::cout << "No friends to display.\n";
    }
    else {
        for (int i = 0; i < currentUser->getFriendCount(); i++) {
            const char* fid = currentUser->getFriendId(i);
            const char* fname = getEntityName(fid);
            std::cout << fid << " - " << fname << "\n";
        }
    }
    printSeparator();
}

// Command 5: View Liked Pages
void SocialNetworkApp::cmdViewLikedPages() const {
    if (!requireUser(currentUser)) return;

    printSeparator();
    std::cout << currentUser->getName() << " - Liked Pages\n";
    printSeparator();

    if (currentUser->getLikedPageCount() == 0) {
        std::cout << "No liked pages to display.\n";
    }
    else {
        for (int i = 0; i < currentUser->getLikedPageCount(); i++) {
            const char* pid = currentUser->getLikedPageId(i);
            const char* pname = getEntityName(pid);
            std::cout << pid << " - " << pname << "\n";
        }
    }
    printSeparator();
}

// Command 6: Like a Post
void SocialNetworkApp::cmdLikePost() {
    if (!requireUser(currentUser)) return;

    char pid[64];
    std::cout << "Enter Post ID to like: ";
    readIdInput(pid);

    if (pid[0] == '\0') { std::cout << "Error: No input received.\n"; return; }

    Post* post = findPost(pid);
    if (!post) {
        std::cout << "Error: Post '" << pid << "' not found.\n";
        return;
    }

    if (post->addLike(currentUser->getId())) {
        std::cout << "Post liked successfully.\n";
    }
}

// Command 7: View Liked List of a Post
void SocialNetworkApp::cmdViewLikedList() const {
    char pid[64];
    std::cout << "Enter Post ID: ";
    readIdInput(pid);

    if (pid[0] == '\0') { std::cout << "Error: No input received.\n"; return; }

    Post* post = findPost(pid);
    if (!post) {
        std::cout << "Error: Post '" << pid << "' not found.\n";
        return;
    }

    std::cout << "Post Liked By:\n";
    if (post->getLikeCount() == 0) {
        std::cout << "  (No likes yet)\n";
    }
    else {
        for (int i = 0; i < post->getLikeCount(); i++) {
            const char* lid = post->getLikedById(i);
            const char* name = getEntityName(lid);
            std::cout << lid << " - " << name << "\n";
        }
    }
}

// Command 8: Comment on a Post
void SocialNetworkApp::cmdPostComment() {
    if (!requireUser(currentUser)) return;

    char pid[64];
    std::cout << "Enter Post ID to comment on: ";
    readIdInput(pid);

    if (pid[0] == '\0') { std::cout << "Error: No input received.\n"; return; }

    Post* post = findPost(pid);
    if (!post) {
        std::cout << "Error: Post '" << pid << "' not found.\n";
        return;
    }

    char commentText[512];
    std::cout << "Enter your comment: ";
    readLineInput(commentText, 512);

    if (commentText[0] == '\0') {
        std::cout << "Error: Comment cannot be empty.\n";
        return;
    }

    // Generate a unique comment ID
    char cid[20] = "c_new";
    char num[10];
    intToStr(post->getCommentCount() + 1, num);
    int len = strLen(cid);
    for (int i = 0; num[i]; i++) cid[len++] = num[i];
    cid[len] = '\0';

    Comment* c = new Comment(cid, currentUser->getId(), commentText);
    if (post->addComment(c)) {
        std::cout << "Comment posted successfully.\n";
    }
    else {
        delete c; // addComment failed (max reached), clean up
    }
}

// Command 9: View a Single Post
void SocialNetworkApp::cmdViewPost() const {
    char pid[64];
    std::cout << "Enter Post ID: ";
    readIdInput(pid);

    if (pid[0] == '\0') { std::cout << "Error: No input received.\n"; return; }

    Post* post = findPost(pid);
    if (!post) {
        std::cout << "Error: Post '" << pid << "' not found.\n";
        return;
    }

    displayPost(post, 1, true); // context=1: show date, show comments
}

// Command 10: See Your Memories (On This Day)
void SocialNetworkApp::cmdSeeMemories() const {
    if (!requireUser(currentUser) || !requireDate(currentDate)) return;

    std::cout << "We hope you enjoy looking back and sharing your memories.\n";
    std::cout << "On this Day\n";

    // Collect posts by currentUser that match day/month but not year
    // (Skip Memory posts - only show original posts)
    int matchCount = 0;
    for (int i = 0; i < postCount; i++) {
        Post* p = posts[i];
        if (!p || p->getType() == POST_MEMORY) continue;
        if (!strMatch(p->getOwnerId(), currentUser->getId())) continue;
        if (p->getDate().isSameDayMonth(currentDate)) matchCount++;
    }

    if (matchCount == 0) {
        std::cout << "No memories to show on this day.\n";
        return;
    }

    // Collect matching posts
    Post** memPosts = new Post * [matchCount];
    int idx = 0;
    for (int i = 0; i < postCount; i++) {
        Post* p = posts[i];
        if (!p || p->getType() == POST_MEMORY) continue;
        if (!strMatch(p->getOwnerId(), currentUser->getId())) continue;
        if (p->getDate().isSameDayMonth(currentDate))
            memPosts[idx++] = p;
    }

    // Sort by year difference ascending (most recent first = smallest diff)
    for (int i = 0; i < matchCount - 1; i++) {
        for (int j = 0; j < matchCount - i - 1; j++) {
            int d1 = memPosts[j]->getDate().yearDiff(currentDate);
            int d2 = memPosts[j + 1]->getDate().yearDiff(currentDate);
            if (d1 > d2) {
                Post* tmp = memPosts[j];
                memPosts[j] = memPosts[j + 1];
                memPosts[j + 1] = tmp;
            }
        }
    }

    // Display grouped by year
    int prevDiff = -1;
    for (int i = 0; i < matchCount; i++) {
        int diff = memPosts[i]->getDate().yearDiff(currentDate);
        if (diff != prevDiff) {
            std::cout << diff;
            if (diff == 1) std::cout << " Year Ago\n";
            else           std::cout << " Years Ago\n";
            prevDiff = diff;
        }
        displayPost(memPosts[i], 1, true);
    }

    delete[] memPosts;
}

// Command 11: Share a Memory
void SocialNetworkApp::cmdShareMemory() {
    if (!requireUser(currentUser) || !requireDate(currentDate)) return;

    char pid[64];
    std::cout << "Enter Post ID to share as memory: ";
    readIdInput(pid);

    if (pid[0] == '\0') { std::cout << "Error: No input received.\n"; return; }

    Post* original = findPost(pid);
    if (!original) {
        std::cout << "Error: Post '" << pid << "' not found.\n";
        return;
    }
    if (original->getType() == POST_MEMORY) {
        std::cout << "Error: Cannot share a memory as a memory.\n";
        return;
    }

    char memText[512];
    std::cout << "Enter your memory text: ";
    readLineInput(memText, 512);

    if (memText[0] == '\0') {
        std::cout << "Error: Memory text cannot be empty.\n";
        return;
    }

    // Generate unique memory ID: "m1", "m2", etc.
    char mid[20] = "m";
    char num[10];
    intToStr(++memoryCounter, num);
    int len = strLen(mid);
    for (int i = 0; num[i]; i++) mid[len++] = num[i];
    mid[len] = '\0';

    Memory* mem = new Memory(mid, memText, currentDate,
        currentUser->getId(), original);
    addPostToArray(mem);

    std::cout << "Memory shared successfully!\n";
}

// Command 12: View Profile (User's Timeline)
void SocialNetworkApp::cmdViewProfile() const {
    if (!requireUser(currentUser)) return;

    printSeparator();
    std::cout << currentUser->getName() << " - Time Line\n";
    printSeparator();

    // Collect all posts owned by currentUser
    int count = 0;
    for (int i = 0; i < postCount; i++) {
        Post* p = posts[i];
        if (p && strMatch(p->getOwnerId(), currentUser->getId()))
            count++;
    }

    if (count == 0) {
        std::cout << "No posts to display.\n";
        printSeparator();
        return;
    }

    Post** userPosts = new Post * [count];
    int idx = 0;
    for (int i = 0; i < postCount; i++) {
        Post* p = posts[i];
        if (p && strMatch(p->getOwnerId(), currentUser->getId()))
            userPosts[idx++] = p;
    }

    // Sort by date descending (newest first) using bubble sort
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (userPosts[j + 1]->getDate().isAfter(userPosts[j]->getDate())) {
                Post* tmp = userPosts[j];
                userPosts[j] = userPosts[j + 1];
                userPosts[j + 1] = tmp;
            }
        }
    }

    for (int i = 0; i < count; i++)
        displayPost(userPosts[i], 1, true); // context=1, show comments

    delete[] userPosts;
    printSeparator();
}

// Command 13: View a Page
void SocialNetworkApp::cmdViewPage() const {
    char pid[64];
    std::cout << "Enter Page ID (e.g. p1): ";
    readIdInput(pid);

    if (pid[0] == '\0') { std::cout << "Error: No input received.\n"; return; }

    Page* page = findPage(pid);
    if (!page) {
        std::cout << "Error: Page '" << pid << "' not found.\n";
        return;
    }

    std::cout << page->getName() << "\n";

    bool anyPost = false;
    for (int i = 0; i < postCount; i++) {
        Post* post = posts[i];
        if (!post) continue;
        if (!strMatch(post->getOwnerId(), pid)) continue;
        displayPost(post, 2, true); // context=2: date on header line
        anyPost = true;
    }

    if (!anyPost) std::cout << "No posts on this page.\n";
}

// ============================================================
// Main Application Loop
// ============================================================

void SocialNetworkApp::Run() {
    int choice = 0;
    bool running = true;

    while (running) {
        cmdShowMenu();
        std::cout << "Enter choice: ";

        if (!(std::cin >> choice)) {
            // Input was not a number - handle gracefully
            std::cout << "Error: Please enter a valid number (1-14).\n";
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
        case 1:  cmdSetDate();          break;
        case 2:  cmdSetCurrentUser();   break;
        case 3:  cmdViewHome();         break;
        case 4:  cmdViewFriendList();   break;
        case 5:  cmdViewLikedPages();   break;
        case 6:  cmdLikePost();         break;
        case 7:  cmdViewLikedList();    break;
        case 8:  cmdPostComment();      break;
        case 9:  cmdViewPost();         break;
        case 10: cmdSeeMemories();      break;
        case 11: cmdShareMemory();      break;
        case 12: cmdViewProfile();      break;
        case 13: cmdViewPage();         break;
        case 14:
            std::cout << "Goodbye!\n";
            running = false;
            break;
        default:
            std::cout << "Error: Invalid choice. Please enter a number between 1 and 14.\n";
        }
    }
}
