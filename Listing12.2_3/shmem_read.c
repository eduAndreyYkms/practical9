#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>

//Размер буфера
#define BUF_SIZE 1024

//Ключ разделяемой памяти
#define SHM_KEY 0x1234

struct shmseg {
  int cnt;
  int complete;
  char buf[BUF_SIZE];
};

int main(int argc, char* argv[]) {
  int shmid;
  //Инициализируем структуру, которая будет указывать на разделяемую память
  struct shmseg* shmp;

  //Получаем файловый дескриптор разделяемой памяти, указываем ключ, размер как размер структуры shmseg, права на чтение и запись
  shmid = shmget(SHM_KEY, sizeof(struct shmseg), 0644|IPC_CREAT);

  //Проверяем, что нет ошибок при создании разделяемой памяти
  if(shmid == -1) {
    perror("не получилось создать разделяемую переменную");
    return 1;
  }

  //Получаем указатель на начало разделяемой памяти
  //Указываем полученный ранее файловый дескриптор, указыващий на разделяемую память
  //Указываем NULL, чтобы система сама определила адрес в разделяемой памяти
  shmp = shmat(shmid, NULL, 0);

  if(shmp == (void*) -1) {
    perror("Не удалось получить указатель на разделяемую память");
    return 1;
  }

  while (shmp->complete != -1) {
    printf("Сегмент разделяемой памяти: \n%s\n", shmp->buf);
    if(shmp->cnt == -1) {
      perror("не смогли прочитать сегмент памяти");
      return 1;
    }
    printf("ЧТЕНИЕ: прочитано %d байтов\n", shmp->cnt);
    sleep(2);
  }
  
  printf("ЧТЕНИЕ: чтение успешно\n");

  //Отключаем разделяемую память от процесса
  if(shmdt(shmp) == -1) {
    perror("Не удалось отключить разделяемую память");
    return 1;
  }

  printf("ЧТЕНИЕ: окончено");
  return 0;
}