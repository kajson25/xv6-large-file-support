#include "kernel/types.h"
#include "kernel/stat.h"
#include "user.h"
#include "kernel/fs.h"

int
main(int argc, char *argv[])
{
	/*
		setkey postavlja sistemski ključ na neku vrednost uz pomoć setkey sistemskog poziva,
		koja se unosi preko parametara komandne linije ili preko STDIN-a.
		Opcije:
		● --help (-h) prikazuje help meni.
		● --secret (-s) uzima ključ sa STDIN-a i pritom sakriva ključ uz pomoć sistemskog
		poziva setecho.
		
	*/
	
	char* temp = "";
	int ckeck = 0;

	if (strcmp(argv[1], "-s") == 0 || strcmp(argv[1], "--secret") == 0){
		printf("Enter the key: ");
		setecho(0);
		gets(temp, 10);
		if(ckeck = atoi(temp)){
			printf("inavild\n");
		} else {
			setkey(atoi(temp));
		}
		setecho(1);
		
	} else if(strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0){
		printf(" you can set the encription key \n by putting the command 'setkey  number you want'\n\n");
		printf(" other option is to put set key -s \n which enables the option to put the secret key\n");

	}
	else {
		setecho(1);
		ckeck = atoi(argv[1]);
		if(ckeck == 0){
			printf("invalid\n");
		} else {
			setkey(atoi(argv[1]));
		}
	}
	
	

	exit();
}
