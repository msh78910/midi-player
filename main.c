#include <stdio.h>
#include <string.h>
#include "MIDI_header.h"
#include <soundio/endian.h>
#include <soundio/soundio.h>

int beep (float freq , int len);

// Run: gcc main.c beep.o libsoundio.so.2 -lm
unsigned int menu();
int openTXT();
int isCorrupted_MIDIFile(FILE* file);
int playMIDI(FILE* file);

int main(int argc, char **argv) {
    printf("%s\n", "Play MIDI Files!");
    int len = beep (500.0f, 1000);

    unsigned int choice;
    while ((choice = menu()) != 0)
    {
        if (choice == 1)
        {
            /* .txt file */
            // openTXT();
        }
        if (choice == 2)
        {
            /* MIDI File */

        }
        if (choice == 3)
        {
            /* Log */

        }
    }
    
    return 0;
}

unsigned int menu(){
    printf("%s\n%s\n%s\n%s\n","Select one of these:",
        "1- Play a .txt File", "2- Play a binary File (.midi)", "0- Exit the app");
    unsigned int choice;
    scanf("%d", &choice);

    return choice;
}

int openTXT() {
    FILE *fptr; 
    fptr = fopen("./musics/Pirates of the Caribbean - He's a Pirate.mid", "r");
    if (fptr != NULL) {
        size_t nfreq = 99;
        miditxtfile midi[nfreq];
        miditxtfile* p = midi;

        /*
            -N G4 -d 500 
            -n -N C4 -d 500 
        */
        char sign[3];
        double value;
        fscanf(fptr, "%s %lf", sign, &value);

        while (!feof(fptr))
        {
            if (strcmp("-N", sign) == 0)
            {
                double k = C3;
                (*p).freq = value;
            } else if (strcmp("-d", sign) == 0)
            {
                (*p).len = value;
            } else if (strcmp("-n", sign) == 0) {
                p++;
            }
            fscanf(fptr, "%s %lf", sign, &value);
        }
        
        for (size_t i = 0; i < nfreq; i++)
        {
            beep(midi[i].freq, midi[i].len);
        }
        

    } else {
        printf("%s" , "couldnt open the file");
    }

    fclose(fptr);

}
// returns 0 if integrated and healthy and ERROR_CODE if it's not
int isCorrupted_MIDIFile(FILE* file) {

    return 0; // is integrated/healthy
}

int playMIDI(FILE* file) {


    return 0;
}


/*
    
    char address[100];
    if (argc > 1) {
        strcpy(address, argv[1]);
    } else {
        puts("Enter the MIDI file's address:");
        /* *address = */ /* fgets(address ,99 , stdin);
    }
    FILE* file = fopen (address, "rb");
    if (file == NULL)  {
        printf("%s %s\n", "couldn't read the file from: ", address);
        return 1; // the appropriate number for failing to read a file
    }
    
    // test the MIDI file integrity
    int integrityStatusCode = 0;
    if ((integrityStatusCode = isCorrupted_MIDIFile(file)) ) {
        printf ("%s%d\n", "file is curropted with the status code ", integrityStatusCode);
        return 1;
    }

    if ( playMIDI(file) ) {
        printf ("%s\n", "Error while playing the file ");
        return 1;
    }

    fclose(file);
    puts ("Read the MIDI file successfully");

    */