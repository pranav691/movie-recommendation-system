# 🎬 Movie Recommendation System (C Program)

A lightweight movie recommendation system written in **C**, using linked
lists and a simple user--movie database.\
It supports storing users, their watch history, calculating genre
frequencies, and recommending movies based on shared interests.


------------------------------------------------------------------------

## 🚀 Features

### ✔ User Management

-   Add new users\
-   Prevents duplicate users

### ✔ Movie Tracking

-   Add **single** or **multiple** movies\
-   Each movie stores:
    -   Title\
    -   Genre(s) --- comma-separated\
    -   Rating

### ✔ Genre Analytics

-   Counts how many times each genre appears in a user's history

### ✔ Recommendations

Recommends movies from other users if they: - Are **unwatched** - Have
rating **≥ 2.5** - Match at least one of the user's preferred genres

### ✔ Persistent Storage

Automatically saves and loads data from:

`database.txt`

------------------------------------------------------------------------

## 📂 File Structure

    |-- movie_recommendation.c
    |-- database.txt        (auto-created)
    |-- README.md

------------------------------------------------------------------------

## 🛠️ Compilation & Execution

Compile using GCC:

``` bash
gcc movie_recommendation.c -o movie_app
```

Run the application:

``` bash
./movie_app
```

------------------------------------------------------------------------

## 📜 Program Menu

Once you run it, you will see:

    1. Add User
    2. Add Single Movie
    3. Add Multiple Movies
    4. List Watched Movies
    5. Recommend Movies
    6. Track Genre Frequency
    7. Exit

------------------------------------------------------------------------

## 📁 Example database.txt Format

    USER Abhi
    MOVIE Inception|SciFi,Thriller|4.8
    MOVIE Matrix|SciFi|4.7
    ENDUSER
    USER John
    MOVIE Avatar|Adventure,SciFi|4.0
    ENDUSER

------------------------------------------------------------------------

## 🔍 How Recommendation Works

1.  Builds a similarity graph based on shared genres\
2.  Identifies preferred genres of the target user\
3.  Searches other users for movies:
    -   Rating ≥ 2.5\
    -   Not already watched\
    -   Shares at least one genre

------------------------------------------------------------------------

## ⚠️ Limitations

-   Max *20 users*\
-   Movie titles and genres *cannot contain spaces*\
-   Memory is not freed on exit\
-   No movie deletion or editing

------------------------------------------------------------------------

## 💡 Future Improvements

-   Support multi-word titles and genres\
-   Better recommendation scoring\
-   Delete/update movies\
-   GUI or web-based frontend
