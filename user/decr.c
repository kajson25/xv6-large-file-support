#include "kernel/types.h"
#include "kernel/stat.h"
#include "user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"

int
main(int argc, char *argv[])
{
	/*
		decr dekriptuje jedan ili više fajlova pozivom decr sistemskog poziva. Ako se izostavi naziv
		datoteke za dekripciju, ispisati help meni.
		Opcije:
		● --help (-h) prikazuje help meni.
		● --decrypt-all (-a) dekriptuje sve enkriptovane fajlove u trenutnom
		direktorijumu.

	*/

	char *files[argc];
	char *current;
	int fd;
	int check;


	 if(strcmp(argv[1], "-h") == 0 || argc <= 1 || strcmp(argv[1], "--help") == 0){
		printf(" you can decrypt the file \n by putting the command 'decr FILENAME'\n\n");
		printf(" other option is 'decr -a ARRAY OF FILENAMES' \n which decrypts all written files\n");

	} else if (strcmp(argv[1], "-a") == 0){ // decr all files
		for(int i = 0; i < argc; i++){
			files[i] = argv[i+1];
			fd = open(files[i], O_RDWR);
			check = decr(fd);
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
		
	}
	else {
		current = argv[1];
		fd = open(current, O_RDWR);
		check = decr(fd);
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
