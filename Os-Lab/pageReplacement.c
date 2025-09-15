#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

// Function to check if a page is in the frame
int isInFrame(int frame[], int frames, int page) {
    for (int i = 0; i < frames; i++) {
        if (frame[i] == page)
            return i;
    }
    return -1;
}

// FIFO Page Replacement
void fifo(int pages[], int n, int frames) {
    int frame[frames], front = 0, pageFaults = 0;
    for (int i = 0; i < frames; i++) frame[i] = -1;
    
    for (int i = 0; i < n; i++) {
        if (isInFrame(frame, frames, pages[i]) == -1) {
            frame[front] = pages[i];
            front = (front + 1) % frames;
            pageFaults++;
        }
    }
    printf("FIFO Page Faults: %d\n", pageFaults);
}

// Optimal Page Replacement
void optimal(int pages[], int n, int frames) {
    int frame[frames], pageFaults = 0;
    for (int i = 0; i < frames; i++) frame[i] = -1;
    
    for (int i = 0; i < n; i++) {
        if (isInFrame(frame, frames, pages[i]) == -1) {
            int replaceIndex = -1, farthest = i;
            for (int j = 0; j < frames; j++) {
                int nextUse = INT_MAX;
                for (int k = i + 1; k < n; k++) {
                    if (pages[k] == frame[j]) {
                        nextUse = k;
                        break;
                    }
                }
                if (nextUse > farthest) {
                    farthest = nextUse;
                    replaceIndex = j;
                }
            }
            if (replaceIndex == -1) replaceIndex = 0;
            frame[replaceIndex] = pages[i];
            pageFaults++;
        }
    }
    printf("Optimal Page Faults: %d\n", pageFaults);
}

// LRU Page Replacement
void lru(int pages[], int n, int frames) {
    int frame[frames], pageFaults = 0, lastUsed[frames];
    for (int i = 0; i < frames; i++) frame[i] = -1;
    
    for (int i = 0; i < n; i++) {
        int index = isInFrame(frame, frames, pages[i]);
        if (index == -1) {
            int lruIndex = 0;
            for (int j = 1; j < frames; j++) {
                if (lastUsed[j] < lastUsed[lruIndex])
                    lruIndex = j;
            }
            frame[lruIndex] = pages[i];
            lastUsed[lruIndex] = i;
            pageFaults++;
        } else {
            lastUsed[index] = i;
        }
    }
    printf("LRU Page Faults: %d\n", pageFaults);
}

// Second Chance Page Replacement
void secondChance(int pages[], int n, int frames) {
    int frame[frames], refBit[frames], front = 0, pageFaults = 0;
    for (int i = 0; i < frames; i++) frame[i] = -1, refBit[i] = 0;
    
    for (int i = 0; i < n; i++) {
        int index = isInFrame(frame, frames, pages[i]);
        if (index != -1) {
            refBit[index] = 1;
        } else {
            while (refBit[front] == 1) {
                refBit[front] = 0;
                front = (front + 1) % frames;
            }
            frame[front] = pages[i];
            refBit[front] = 1;
            front = (front + 1) % frames;
            pageFaults++;
        }
    }
    printf("Second Chance Page Faults: %d\n", pageFaults);
}

//taking input from the user
int main() {
    int n, frames, choice;
    printf("Enter the number of pages: ");
    scanf("%d", &n);
    
    int pages[n];
    printf("Enter the reference string: ");
    for (int i = 0; i < n; i++) scanf("%d", &pages[i]);
    
    printf("Enter the number of frames: ");
    scanf("%d", &frames);
    
    do {
        printf("\nChoose Page Replacement Algorithm:\n");
        printf("1. FIFO\n2. Optimal\n3. LRU\n4. Second Chance\n5. Exit\nEnter choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1: fifo(pages, n, frames); break;
            case 2: optimal(pages, n, frames); break;
            case 3: lru(pages, n, frames); break;
            case 4: secondChance(pages, n, frames); break;
            case 5: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 5);
    
    return 0;
}
