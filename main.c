#include<stdio.h>
#include<raylib.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>

int main(int argc,char *argv[]){
  char *suffix=".zip";
  if (argc != 2 && argc !=3){
    printf("enter file to be compressed %s",argv[0]);
    return 0;
  }
  char *fn=argv[1];
  bool decompress=false;
  if (argc==2){
    fn=argv[1];
  }
  else if(argc==3){
    char *decompressed_output=argv[1];
    if (!strcmp(decompressed_output,"-d")){
      decompress=true;
      fn=argv[2];
    }
  }

  char out_fn[512];
  snprintf(out_fn, sizeof(out_fn), "%s%s", fn, suffix);

  FILE* input_fp=fopen(fn,"rb");
  if (input_fp  == NULL){
    perror("failed to open the compressed file ");
    return -1;
  }

  fseek(input_fp,0L,SEEK_END);
  long long input_data_size=ftell(input_fp);
  printf("file size: %lld\n", input_data_size);
  rewind(input_fp);

  unsigned char *input_data=malloc(input_data_size);
  int c;
  long x=0;
  while((c=getc(input_fp))!=EOF){
    input_data[x++]=c;
  }
  fclose(input_fp);

  
  FILE* output_fp=fopen(out_fn,"wb");
  if (output_fp  == NULL){
    perror("failed to open output file");
    return -1;
  }

  int output_data_size=0;
  if(decompress){
  unsigned char *decompressed_data=DecompressData(input_data,(int)input_data_size,&output_data_size);
  printf("data decompressed\n");
  for(int i=0;i<output_data_size;i++){
    putc(decompressed_data[i],output_fp);
  }
  MemFree(decompressed_data);
  }else{
  unsigned char *compressed_data=CompressData(input_data,(int)input_data_size,&output_data_size);
  printf("data compressed\n");
  for(int i=0;i<output_data_size;i++){
    putc(compressed_data[i],output_fp);
  }
  MemFree(compressed_data);
  }

  fclose(output_fp);
  return 0;
}
