#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  char command[64];

  while (1) {
    printf(" [s] Save [l] Load [q] Quit");
  }

  int save_note() {
    char note[256];
    printf("Enter in the text, you would like to be in the note!:");
    if (fgets(note, sizeof note, stdin) == NULL) {
      fprintf(stderr, "Could not read a note.\n");
      return 1;
    }
    note[strcspn(note, "\n")] = '\0';
    FILE *fptr = fopen("notes.db", "wb");
    if (fptr == NULL) {
      printf("Error opening notetaking database!\n");
      return 1;
    }
    fwrite(note, 1, strlen(note), fptr);
    fclose(fptr);
    return 0;
  }

  int load_note() {
    char note[256];
    FILE *fptr = fopen("notes.db", "rb");
    if (fptr == NULL) {
      printf("Error opening notetaking database!\n");
      return 1;
    }

    size_t bytes_read = fread(note, 1, sizeof note - 1, fptr);
    if (ferror(fptr)) {
      fprintf(stderr, "Could not read notes.db\n");
      fclose(fptr);
      return 1;
    }
    note[bytes_read] = '\0';
    printf("%s\n", note);
    return 0;
  }
