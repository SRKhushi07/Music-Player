#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <mmsystem.h>
#include "music_player.h"
#pragma comment(lib, "winmm.lib")
Song *head = NULL;
Song *tail = NULL;
void addSong(int id, char title[], char artist[], char filename[]) {
    Song *newSong = (Song *)malloc(sizeof(Song));
    if (newSong == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }
    newSong->id = id;
    strcpy(newSong->title, title);
    strcpy(newSong->artist, artist);
    strcpy(newSong->filename, filename);
    newSong->prev = tail;
    newSong->next = NULL;
    if (head == NULL) {
        head = newSong;
    } else {
        tail->next = newSong;
    }
    tail = newSong;
}
void displaySongs() {
    Song *temp = head;
    if (temp == NULL) {
        printf("Playlist is empty.\n");
        return;
    }
    printf("\n========== SONG PLAYLIST ==========\n");
    while (temp != NULL) {
        printf("ID: %d | Title: %s | Artist: %s\n",
               temp->id, temp->title, temp->artist);
        temp = temp->next;
    }
}
Song* searchSong(char keyword[]) {
    Song *temp = head;
    while (temp != NULL) {
        if (strstr(temp->title, keyword) != NULL ||
            strstr(temp->artist, keyword) != NULL) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}
void playSong(Song *song) {
    if (song == NULL) {
        printf("Invalid song!\n");
        return;
    }
    // Stop any previous playback first.
    mciSendString("stop music", NULL, 0, NULL);
    mciSendString("close music", NULL, 0, NULL);
    char command[600];
    sprintf(command, "open \"%s\" type mpegvideo alias music",
            song->filename);
    if (mciSendString(command, NULL, 0, NULL) != 0) {
        printf("Unable to open MP3 file.\n");
        return;
    }
    if (mciSendString("play music", NULL, 0, NULL) != 0) {
        printf("Unable to play MP3 file.\n");
        mciSendString("close music", NULL, 0, NULL);
        return;
    }
    printf("Now playing: %s\n", song->title);
}
void pauseSong() {
    mciSendString("pause music", NULL, 0, NULL);
    printf("Playback paused.\n");
}
void resumeSong() {
    mciSendString("resume music", NULL, 0, NULL);
    printf("Playback resumed.\n");
}
void stopSong() {
    mciSendString("stop music", NULL, 0, NULL);
    mciSendString("close music", NULL, 0, NULL);
    printf("Playback stopped.\n");
}
void freePlaylist() {
    Song *temp = head;
    while (temp != NULL) {
        Song *nextSong = temp->next;
        free(temp);
        temp = nextSong;
    }
    head = NULL;
    tail = NULL;
}