#ifndef MUSIC_PLAYER_H
#define MUSIC_PLAYER_H
typedef struct Song {
    int id;
    char title[100];
    char artist[100];
    char filename[260];
    struct Song *prev;
    struct Song *next;
} Song;
extern Song *head;
extern Song *tail;
// Playlist operations
void addSong(int id, char title[], char artist[], char filename[]);
void displaySongs();
Song* searchSong(char keyword[]);
void freePlaylist();
// Playback operations
void playSong(Song *song);
void pauseSong();
void resumeSong();
void stopSong();
#endif
