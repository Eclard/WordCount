#include<stdio.h>
#include<string.h>
#include<ctype.h>
int countCharacters(FILE *f){
	int count = 0;
	int ch;
	while((ch = fgetc(f)) != EOF){
		count++; 
	} 
	return count;
}

int countWords(FILE *f){
	int count = 0;
	int ch;
	int in_word = 0;
	while((ch = fgetc(f)) != EOF){
		if(ch == ' ' || ch == ',' || ch == '\t' || ch == '\n' ||ch =='#'){
			in_word = 0;
		}else if(in_word == 0){
			in_word = 1;
			count++;
		}
	}
	return count;
}

int main(int argc,char *argv[]){

	if(argc!=3){
		printf("使用方法: %s [-c/-w] 文件名\n", argv[0]);
        printf("示例: %s -c input.txt\n", argv[0]);
        return 1;
	}

	FILE *file = fopen(argv[2],"r");
	if(file == NULL){
		printf("无法打开文件 %s\n", argv[2]);
        return 1;
	}

	if((strcmp(argv[1],"-c"))==0){
		int characters = countCharacters(file);
		printf("字符数：%d\n", characters);
	}else if((strcmp(argv[1],"-w"))==0){
		int words =  countWords(file);
		printf("单词数：%d\n", words);
	}else{
        printf("参数无效，只能使用 -c 或 -w\n");
        fclose(file);
        return 1;
    }

    fclose(file);
    return 0;
}
