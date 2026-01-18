#include "kernel/types.h"
#include "kernel/stat.h"
#include "user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"

void fillArr(char arr[512], int size){

	char j = 'a';
	for(int i = 0; i < size; i++, j++){
		if(j <= 'z'){
			arr[i] = j;
		} else {
			j = 'a';
		}
	}

}

int
main(int argc, char *argv[])
{
	/*
		blockwriter kreira novu datoteku u trenutnom direktorijumu koja je zadate veličine u
		blokovima sa zadatim nazivom. Pretpostavljene vrednosti su 150 blokova i ime datoteke
		long.txt. Korisnik ovog programa može da izmeni te vrednosti argumentima komadne
		linije.
		Opcije:
		● --help (-h) prikazuje help meni.
		● --output-file (-o) FILENAME postavlja ime za novokreiranu datoteku
 		FILENAME.
		● --blocks (-b) BLOCKS postavlja broj blokova za ispisivanje na BLOCKS.
	*/

	// zovem open i smisljam kako da ga popunim slovima od a-z dok ne umre

	//char* fileName = "";
	//int blockNo = 0;

	
	int size = 512;
	char arr[size];
	fillArr(arr, size);

	char* fileName = "log.txt";
	int blockNo = 150;
	int fd;

	if(strcmp(argv[1], "-h") == 0){
		printf(" you can make file and set its name \n by putting the command '-o FILENAME'\n\n");
		printf(" other option is to set the number\n of blocks for the file by typing '-b NUM'\n");

	} else if(strcmp(argv[1], "-o") == 0){
		fileName = argv[2];
		fd = open(fileName, O_RDWR | O_CREATE);
		for(int i = 0; i < blockNo; i++){
			write(fd, arr, size);
			printf("writing block %d\n", i);
		}

	} else if(strcmp(argv[1], "-b") == 0){
		blockNo = (int)argv[2];
		fd = open(fileName, O_RDWR | O_CREATE);
		for(int i = 0; i < blockNo; i++){
			write(fd, arr, size);
			printf("writing block %d\n", i);
		}

	} else if(argc == 1){
		fd = open(fileName, O_RDWR | O_CREATE);
		for(int i = 0; i < blockNo; i++){
			write(fd, arr, size);
			printf("writing block %d\n", i);
		}
		close(fd);
	} else if(argc == 5){
		if(strcmp(argv[1], "-o") == 0){
			fileName = argv[2];
			
			if(strcmp(argv[3], "-b") == 0)
				blockNo = (int)argv[4];

			fd = open(fileName, O_RDWR | O_CREATE);
			for(int i = 0; i < blockNo; i++){
				write(fd, arr, size);
				printf("writing block %d\n", i);
			}
		} else if(strcmp(argv[1], "-b") == 0){
			blockNo = (int)argv[2];
			
			
			if(strcmp(argv[3], "-o") == 0)
				fileName = argv[4];

			fd = open(fileName, O_RDWR | O_CREATE);
			for(int i = 0; i < blockNo; i++){
				write(fd, arr, size);
				printf("writing block %d\n", i);
			}
		}
	}
	

	exit();
}
