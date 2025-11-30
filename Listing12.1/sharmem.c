#include <stdio.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

int main() {
  const char *shm_name = "/my_shared_memory";
  const int SIZE = 4096;

  // Создание разделяемой памяти, тут получаем файловый дескриптор
  int shm_fd = shm_open(shm_name, O_CREAT | O_RDWR, 0666);
  ftruncate(shm_fd, SIZE);

  pid_t pid = fork();

  if(pid == 0) {
    //В дочернем процессе пытаемся прочитать из разделяемой памяти сообщение

    //Получаем виртуальное адресное пространство процесса (проще говоря, получаем буффер, где хранится получаемое сообщение);
    //Здесь то и указываем файловый дескриптор разделяемой памяти, который нужно отобразить
    char* shared_mem = (char*)mmap(0, SIZE, PROT_READ, MAP_SHARED, shm_fd, 0);
    printf("Дочерний процесс прочитал: ");
    printf("%s", shared_mem);
    munmap(shared_mem, SIZE);
  } else {
    // В родительском процессе мы записываем в разделяемую память сообщение

    //Также получаме виртуальное адресное пространство процесса (буффер, куда будем класть сообщение)
    char* shared_mem = (char*) mmap(0, SIZE, PROT_WRITE, MAP_SHARED, shm_fd, 0);
    const char *message = "Вам пришло сообщение из родительского процесса!";
    //Перенаправляем сообщение в буфер разделяемой памяти.
    sprintf(shared_mem, "%s", message);

    //Прекращаем отображать файл в адресное пространство процесса
    munmap(shared_mem, SIZE);

    //Ожидаем дочерний процесс
    wait(NULL);
  }

  //Удаляем разделяемую память
  shm_unlink(shm_name);
  return 0;
}
