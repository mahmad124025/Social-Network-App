# Social Network App

A Facebook-inspired social network simulation built in C++ using Object-Oriented Programming, developed with a project partner — implements custom classes for Users, Pages, Posts, Comments, and Dates with manual dynamic memory management (no STL containers).

## Features
- User accounts with friend lists and liked pages (dynamic arrays)
- Three post types: Simple posts, Activity posts (feeling/making/celebrating), and Memory posts (re-shared posts)
- Like and comment system for posts
- Home feed showing friends' and liked pages' posts from the last 24 hours
- User profile/timeline showing all posts sorted by date
- "On This Day" memories feature — resurfaces past posts from the same day/month
- Share a past post as a memory
- Page view showing all posts by a page
- Custom string utility library (no `<cstring>` used — manual string handling)
- Data loaded from text files (Users, Pages, Posts, Comments)

## Technologies
- C++ (OOP: classes, inheritance, encapsulation, dynamic memory management, custom string utilities)

## How to Run
1. Clone the repository
2. Compile: `g++ main.cpp SocialNetworkApp.cpp -o output`
3. Make sure `Users.txt`, `Pages.txt`, `Posts.txt`, and `Comments.txt` are in the same directory
4. Run: `./output`

## Contributors
- Muhammad Ahmad (me)
- Muhammad Ahmad (project partner)
