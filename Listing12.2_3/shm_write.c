#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>
#include <unistd.h>

#define BUF_SIZE 1024
#define SHM_KEY 0x1234

struct shmseg {
  int cnt;
  int complete;
  char buf[BUF_SIZE];
};

int fill_buffer(char* bufptr, int size) {
  static char ch = 'A';
  int filled_count;

  memset(bufptr, ch, size - 1);
  bufptr[size - 1] = '\0'; 
  if(ch > 122) {
    ch = 65;
  }
  if((ch >= 65) && (ch <= 122)) {
    if((ch>=91) && (ch <= 96)) {
      ch = 65;
    }
  }
  filled_count = strlen(bufptr);

  ch++;
  return filled_count;
};

int main(int argc, char* argv[]) {
  int shmid, numtimes;

  //Указатель на разделяемую память
  struct shmseg* shmp = NULL;

  //Буфер для записи
  char* bufptr = NULL;

  int spaceavailable;

  //Создаем разделяемую память, указываем адрес 0x1234, размер как у структуры shmseg, указываем права 0666 и право на создание
  shmid = shmget(SHM_KEY, sizeof(struct shmseg), 0644|IPC_CREAT);
  
  //Обрабатываем ошибку создания
  if(shmid == -1) {
    perror("не удалось создать разделяемую память");
    return 1;
  }

  // Берём разделяемую память,
  // Указываем, чтобы адрес выбрала система, 
  // указываем флаг на чтение и запись 

  //Получаем указатель на начало сегмента 
  shmp = shmat(shmid, NULL, 0);

  if(shmp == (void*) -1) {
    perror("не удалось получить разделяемую память");
    return 1;
  }

  // Указываем указатель буфера на указатель разделямой памяти в структуре shmseg
  bufptr = shmp->buf;

  spaceavailable = BUF_SIZE;

  for(numtimes = 0; numtimes < 5; numtimes++) {
    shmp->cnt = fill_buffer(bufptr, spaceavailable);
    shmp->complete = 0;
    printf("ЗАПИСЬ: записано %d байтов\n", shmp->cnt);
    bufptr = shmp->buf;
    spaceavailable = BUF_SIZE;
    sleep(3);
  }

  printf("ЗАПИСЬ: записано %d строк\n", numtimes);

  shmp->complete = 1;

  //Отключаем общую память от процесса и заодно проверяем, что успешно
  if(shmdt(shmp) == -1) {
    perror("не удалось отключить разделяемую память");
    return 1;
  }
  
  //Удаляем разделяемую память
  //Для этого используем управление разделяемой памятью
  //И указываем флаг на удаление
  if(shmctl(shmid, IPC_RMID, 0) == -1) {
    perror("не удалось удалить разделяемую память");
    return 1;
  }

  printf("Запись окончена!\n");
  return 0;
}