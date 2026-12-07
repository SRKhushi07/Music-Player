#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "music_player.h"
// Find song using its ID
Song* findSongById(int id) {
    Song *temp = head;
    while (temp != NULL) {
        if (temp->id == id) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}
// Display main menu
void displayMenu() {
    printf("\n====================================\n");
    printf("          MUSIC PLAYER\n");
    printf("====================================\n");
    printf("1. Display Playlist\n");
    printf("2. Search Song\n");
    printf("3. Play Song\n");
    printf("4. Pause Song\n");
    printf("5. Resume Song\n");
    printf("6. Stop Song\n");
    printf("7. Exit\n");
    printf("====================================\n");
    printf("Enter your choice: ");
}
int main() {
    int choice, id;
    char keyword[100];
    char input[20];
    Song *currentSong = NULL;
    Song *result = NULL;
    // Initialize playlist with sample songs
    addSong(1, "Perfect", "Ed Sheeran", "music/Perfect.mp3");
    addSong(2, "Photograph", "Ed Sheeran", "music/Photograph.mp3");
    addSong(3, "Night Changes", "One Direction", "music/Night Changes.mp3");
    addSong(4, "Until I Found You", "Stephen Sanchez",
            "music/Until I Found You.mp3");
    printf("\nWelcome to Music Player!\n");
    do {
        displayMenu();
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }
        choice = atoi(input);
        switch (choice) {
            case 1:
                // Display playlist
                displaySongs();
                break;
            case 2:
                // Search song
                printf("\nEnter song title or artist: ");
                if (fgets(keyword, sizeof(keyword), stdin) == NULL) {
                    break;
                }
                keyword[strcspn(keyword, "\n")] = '\0';
                result = searchSong(keyword);
                if (result != NULL) {
                    printf("\nSong Found!\n");
                    printf("ID: %d\n", result->id);
                    printf("Title: %s\n", result->title);
                    printf("Artist: %s\n", result->artist);
                    printf("\nDo you want to play this song? (1 = Yes, 0 = No): ");
                    if (fgets(input, sizeof(input), stdin) == NULL) {
                        break;
                    }
                    if (atoi(input) == 1) {
                        currentSong = result;
                        playSong(currentSong);
                    }
                } else {
                    printf("\nSong not found!\n");
                }
                break;
            case 3:
                // Play song using ID
                displaySongs();
                printf("\nEnter Song ID to play: ");
                if (fgets(input, sizeof(input), stdin) == NULL) {
                    break;
                }
                id = atoi(input);
                currentSong = findSongById(id);
                if (currentSong != NULL) {
                    playSong(currentSong);
                } else {
                    printf("\nInvalid Song ID!\n");
                }
                break;
            case 4:
                // Pause playback
                pauseSong();
                break;
            case 5:
                // Resume playback
                resumeSong();
                break;
            case 6:
                // Stop playback
                stopSong();
                currentSong = NULL;
                break;
            case 7:
                // Exit application
                stopSong();
                freePlaylist();
                printf("\nThank you for using Music Player!\n");
                printf("Exiting application...\n");
                break;
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    } while (choice != 7);
    return 0;
}