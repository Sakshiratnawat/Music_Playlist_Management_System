
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ==========================================
// DOUBLY LINKED LIST
// ==========================================

struct Song {
    char title[100];
    char artist[100];

    struct Song *prev;
    struct Song *next;
};

// ==========================================
// CIRCULAR LINKED LIST
// ==========================================

struct CircularSong {
    char title[100];
    char artist[100];

    struct CircularSong *next;
};

// Global pointers
struct Song *head = NULL;
struct Song *tail = NULL;
struct Song *current = NULL;

struct CircularSong *cHead = NULL;
struct CircularSong *cTail = NULL;

int songCount = 0;

// ==========================================
// INPUT FUNCTION
// ==========================================

void readLine(char prompt[], char text[], int size) {
    printf("%s", prompt);

    if (fgets(text, size, stdin) != NULL) {
        text[strcspn(text, "\n")] = '\0';
    }
}

// ==========================================
// ADD SONG TO CIRCULAR LINKED LIST
// ==========================================

void addToCircularList(char title[], char artist[]) {

    struct CircularSong *newNode;

    newNode = (struct CircularSong *)
              malloc(sizeof(struct CircularSong));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    strcpy(newNode->title, title);
    strcpy(newNode->artist, artist);

    if (cHead == NULL) {
        cHead = newNode;
        cTail = newNode;
        newNode->next = cHead;
    }
    else {
        cTail->next = newNode;
        cTail = newNode;
        cTail->next = cHead;
    }
}

// ==========================================
// ADD SONG
// ==========================================

void addSong() {

    struct Song *newNode;

    char title[100];
    char artist[100];

    readLine("Enter Song Title: ", title, 100);
    readLine("Enter Artist Name: ", artist, 100);

    if (title[0] == '\0' || artist[0] == '\0') {
        printf("Title and artist cannot be empty!\n");
        return;
    }

    newNode = (struct Song *)
              malloc(sizeof(struct Song));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    strcpy(newNode->title, title);
    strcpy(newNode->artist, artist);

    newNode->prev = tail;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
        tail = newNode;
        current = newNode;
    }
    else {
        tail->next = newNode;
        tail = newNode;
    }

    addToCircularList(title, artist);

    songCount++;

    printf("\nSong added successfully!\n");
}

// ==========================================
// DISPLAY PLAYLIST
// ==========================================

void displayPlaylist() {

    struct Song *temp = head;
    int i = 1;

    if (head == NULL) {
        printf("\nPlaylist is empty!\n");
        return;
    }

    printf("\n========== YOUR PLAYLIST ==========\n");

    while (temp != NULL) {

        printf("%d. %s - %s\n",
               i, temp->title, temp->artist);

        temp = temp->next;
        i++;
    }

    printf("Total Songs: %d\n", songCount);
}

// ==========================================
// SEARCH SONG
// ==========================================

void searchSong() {

    char title[100];
    struct Song *temp = head;

    int found = 0;

    readLine("Enter song title to search: ", title, 100);

    while (temp != NULL) {

        if (strcmp(temp->title, title) == 0) {

            printf("\nSong Found!\n");
            printf("Title: %s\n", temp->title);
            printf("Artist: %s\n", temp->artist);

            found = 1;
            break;
        }

        temp = temp->next;
    }

    if (!found) {
        printf("\nSong not found!\n");
    }
}

// ==========================================
// DELETE FROM CIRCULAR LINKED LIST
// ==========================================

void deleteFromCircularList(char title[]) {

    struct CircularSong *temp;
    struct CircularSong *previous;

    if (cHead == NULL) {
        return;
    }

    temp = cHead;
    previous = cTail;

    do {

        if (strcmp(temp->title, title) == 0) {

            if (cHead == cTail) {
                cHead = NULL;
                cTail = NULL;
            }
            else {
                previous->next = temp->next;

                if (temp == cHead) {
                    cHead = temp->next;
                }

                if (temp == cTail) {
                    cTail = previous;
                }

                cTail->next = cHead;
            }

            free(temp);
            return;
        }

        previous = temp;
        temp = temp->next;

    } while (temp != cHead);
}

// ==========================================
// DELETE SONG
// ==========================================

void deleteSong() {

    char title[100];

    struct Song *temp = head;

    readLine("Enter song title to delete: ", title, 100);

    while (temp != NULL &&
           strcmp(temp->title, title) != 0) {

        temp = temp->next;
    }

    if (temp == NULL) {
        printf("\nSong not found!\n");
        return;
    }

    if (temp->prev != NULL) {
        temp->prev->next = temp->next;
    }
    else {
        head = temp->next;
    }

    if (temp->next != NULL) {
        temp->next->prev = temp->prev;
    }
    else {
        tail = temp->prev;
    }

    if (current == temp) {
        if (temp->next != NULL) {
            current = temp->next;
        }
        else {
            current = temp->prev;
        }
    }

    deleteFromCircularList(title);

    free(temp);

    songCount--;

    printf("\nSong deleted successfully!\n");
}

// ==========================================
// PLAY NEXT SONG
// ==========================================

void playNextSong() {

    if (current == NULL) {
        printf("\nPlaylist is empty!\n");
        return;
    }

    if (current->next != NULL) {
        current = current->next;

        printf("\nNow Playing: %s - %s\n",
               current->title, current->artist);
    }
    else {
        printf("\nYou have reached the last song!\n");
    }
}

// ==========================================
// PLAY PREVIOUS SONG
// ==========================================

void playPreviousSong() {

    if (current == NULL) {
        printf("\nPlaylist is empty!\n");
        return;
    }

    if (current->prev != NULL) {
        current = current->prev;

        printf("\nNow Playing: %s - %s\n",
               current->title, current->artist);
    }
    else {
        printf("\nYou are already at the first song!\n");
    }
}

// ==========================================
// PLAY FIRST SONG
// ==========================================

void playFirstSong() {

    if (head == NULL) {
        printf("\nPlaylist is empty!\n");
        return;
    }

    current = head;

    printf("\nNow Playing: %s - %s\n",
           current->title, current->artist);
}

// ==========================================
// PLAY LAST SONG
// ==========================================

void playLastSong() {

    if (tail == NULL) {
        printf("\nPlaylist is empty!\n");
        return;
    }

    current = tail;

    printf("\nNow Playing: %s - %s\n",
           current->title, current->artist);
}

// ==========================================
// REPEAT PLAYLIST USING CIRCULAR LINKED LIST
// ==========================================

void repeatPlaylist() {

    struct CircularSong *temp;

    if (cHead == NULL) {
        printf("\nPlaylist is empty!\n");
        return;
    }

    printf("\n====== REPEAT PLAYLIST ======\n");

    temp = cHead;

    do {

        printf("%s - %s\n",
               temp->title, temp->artist);

        temp = temp->next;

    } while (temp != cHead);

    printf("\nPlaylist completed one circular cycle!\n");
    printf("The last song connects back to the first song.\n");
}

// ==========================================
// FREE MEMORY
// ==========================================

void freeMemory() {

    struct Song *temp;
    struct CircularSong *cTemp;

    while (head != NULL) {

        temp = head;
        head = head->next;

        free(temp);
    }

    while (cHead != NULL) {

        cTemp = cHead;
        cHead = cHead->next;

        free(cTemp);

        if (cHead == cTemp) {
            break;
        }
    }

    tail = NULL;
    current = NULL;
    cTail = NULL;
}

// ==========================================
// MAIN FUNCTION
// ==========================================

int main() {

    int choice;

    do {

        printf("\n");
        printf("========================================\n");
        printf("       MUSIC PLAYLIST MANAGEMENT\n");
        printf("========================================\n");

        printf("1. Add Song\n");
        printf("2. Delete Song\n");
        printf("3. Display Playlist\n");
        printf("4. Search Song\n");
        printf("5. Play Next Song\n");
        printf("6. Play Previous Song\n");
        printf("7. Play First Song\n");
        printf("8. Play Last Song\n");
        printf("9. Repeat Playlist\n");
        printf("10. Exit\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {

            printf("\nInvalid input! Please enter a number.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            continue;
        }

        // Clear input buffer
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);

        switch (choice) {

            case 1:
                addSong();
                break;

            case 2:
                deleteSong();
                break;

            case 3:
                displayPlaylist();
                break;

            case 4:
                searchSong();
                break;

            case 5:
                playNextSong();
                break;

            case 6:
                playPreviousSong();
                break;

            case 7:
                playFirstSong();
                break;

            case 8:
                playLastSong();
                break;

            case 9:
                repeatPlaylist();
                break;

            case 10:
                printf("\nThank you for using Music Playlist!\n");
                freeMemory();
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 10);

    return 0;
}
