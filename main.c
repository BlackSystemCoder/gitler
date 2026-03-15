#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>

struct stat sb;
char yn;


void gitlermkdir(char dir[]) {
#if _WIN32
	mkdir(dir);
#else 
	mkdir(dir, 0775);
#endif
}

int main(int argc, char *argv[]) {
	if (argc < 2) {
		printf("unknown arg \n");
		return 1;
	}
	if (strcmp(argv[1], "help") == 0) {
		printf("GITLER VERSION CONTOL SYSTEM\n");
		printf("COMMANDS:\n");
		printf("init - initialize a repository\n");
		printf("createversion - create a new version\n");
		printf("removeversion - remove a new version\n");
		return 0;
	}
	if (strcmp(argv[1], "init") == 0) {
		printf("initializing... \n");
		gitlermkdir("./.gitler");
		gitlermkdir("./.gitler/versions/");
		return 0;
	}
	if (strcmp(argv[1], "createversion") == 0){
		if (argc < 3) {
			printf("not enough args \n");
			return 1;
		}
		if (argc > 3) {
			printf("too many args \n");
			return 1;
		}
		if (stat("./.gitler/versions", &sb) == 0) {
			char versionpath[512] = "./.gitler/versions/";
			strcat(versionpath, argv[2]);
			gitlermkdir(versionpath);
			#ifdef _WIN32
				char command[512] = "robocopy . ";
				strcat(command, versionpath);
				strcat(command, " /E /COPY:DAT /XD .gitler");
			#else
				char command[512] = "cp -rp ./* ";
				strcat(command, versionpath);
			#endif
			system(command);
			return 0;
			
		} else {
			printf("please init repository first! \n");
			return 1;
		}}
	if (strcmp(argv[1], "removeversion") == 0){
		if (argc < 3) {
			printf("not enough args \n");
			return 1;
		}
		if (argc > 3) {
			printf("too many args \n");
			return 1;
		}
		if (stat("./.gitler/versions", &sb) == 0) {

			#ifdef _WIN32
				char versionpath[512] = ".gitler\\versions\\";	
				char command[1024] = "rmdir /s /q ";
			#else
				char versionpath[512] = "./.gitler/versions/";
				char command[1024] = "rm -rf ";
			#endif
			strcat(versionpath, argv[2]);
			strcat(command, versionpath);
			while(1)
			{
				printf("ARE YOU SURE TO REMOVE THIS VERSION? y/n: ");
				scanf("%c", &yn);
				
				if(yn == 'y' ||  yn == 'Y') {
					printf("REMOVING...\n");
					system(command);
					printf("DONE!\n");
					return 0;
				}
				else if(yn == 'n' || yn == 'N') {
					printf("OK!\n");
					return 1;
				}
			}
			
		} else {
			printf("version does not exists! \n");
		}
	} else {
		printf("please init repository first! \n");
		return 1;
	}
	
	return 0;
}
