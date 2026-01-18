#include "kernel/types.h"
#include "kernel/stat.h"
#include "user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"

int
main(int argc, char *argv[])
{
	/*
		encr enkriptuje jedan ili više fajlova pozivom encr sistemskog poziva. Ako se izostavi naziv
		datoteke za enkripciju, ispisati help meni.
		Opcije:
		● --help (-h) prikazuje help meni.
		● --encrypt-all (-a) enkriptuje sve ne-enkriptovane fajlove u trenutnom
		direktorijumu.

	*/

	char *files[argc];
	char *current;
	int fd;
	int check;


	if (strcmp(argv[1], "-a") == 0 || strcmp(argv[1], "--encrypt-all") == 0){ // encr all files
		for(int i = 0; i < argc; i++){
			files[i] = argv[i+1];
			fd = open(files[i], O_RDWR);
			check = encr(fd);
			switch(check){
				case -1: printf("key not set\n");
					 break;
				case -2: printf("tdev type\n");
					 break;
				case -3: printf("already encr\n");
					 break;

			}
			close(fd);
		}
		
	} else if(strcmp(argv[1], "-h") == 0 || argc <= 1 || strcmp(argv[1], "--help") == 0){
		printf(" you can encrypt the file \n by putting the command 'encr FILENAME'\n\n");
		printf(" other option is 'encrypt -a ARRAY OF FILENAMES' \n which encrypts all written files\n");

	}
	else {
		current = argv[1];
		fd = open(current, O_RDWR);
		check = encr(fd);
		switch(check){
			case -1: printf("key not set\n");
				 break;
			case -2: printf("tdev type\n");
				 break;
			case -3: printf("already encr\n");
				 break;

		}
		close(fd);
		
	}
	
	exit();
}
