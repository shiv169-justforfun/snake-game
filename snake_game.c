#include <stdio.h>
#include <termios.h>
#include <fcntl.h>   /*for kbhit() → detects key press instantly getch() → reads key without enter*/
#include <stdlib.h>
#include <unistd.h>   //for unsleep which delays the game so that game doesnot run super fast 
#include <time.h>

#define max 50

int game_over = 0, issnake = 0, score = 0;
int delay_time;
int length = 3, height = 35, width = 80;
int snake_x[max], snake_y[max];
int speed = 300000;
int food_x, food_y;
int left = 0, right = 1, up = 2, down = 3;
int direction;

void grid_print(int height, int width);

void move_snake(int direction);

void input();

void collision();

void food_eating();

void update_speed();

int main(void) {

  food_x = rand() % (height - 2) + 1;
  food_y = rand() % (width - 2) + 1;

  struct termios oldt, newt;
  tcgetattr(STDIN_FILENO, &oldt);
  newt = oldt;

  newt.c_lflag &= ~(ICANON | ECHO);   // disable buffering + echo
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);

  fcntl(STDIN_FILENO, F_SETFL, O_NONBLOCK);  // non-blocking
  srand(time(NULL));

  snake_x[0] = 2; snake_y[0] = 4;  // head
  snake_x[1] = 2; snake_y[1] = 3;
  snake_x[2] = 2; snake_y[2] = 2;
  direction = right; 
  while (game_over == 0) 
  {
    system("clear"); 
    printf("game running-->\n");
    input();
    printf("Dir: %d | Head: %d %d\n", direction, snake_x[0], snake_y[0]);
    move_snake(direction);
    food_eating();
    collision();
    printf("Score: %d | Length: %d\n", score, length);
    grid_print(35, 80);
    usleep(speed);    //delay in ms.

  }
  printf("Head: %d %d | Food: %d %d\n", snake_x[0], snake_y[0], food_x, food_y);
  printf("\n\nGAME OVER!!\n");
  printf("Final Score: %d\n", score);
  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

  return 0;
}


void grid_print(int height, int width)
{
  for(int i = 0; i < height; i++)
  {
    for(int j = 0; j < width; j++)
    {
      issnake = 0;
      for(int k = 0; k < length; k++)
      {
        if(snake_x[k] == i && snake_y[k] == j) 
        {
          issnake = 1;
          break;
        }
      }
      if(issnake == 1) printf("O");
      else if (i == height-1) printf("_");
      else if(j == width - 1) printf("|");
      else if (i == 0) printf("_");
      else if (j == 0) printf("|");
      else if(i == food_x && j == food_y) printf("*");
      else printf(".");
    }
    printf("\n");
  }

}


void move_snake(int direction)
{
  for(int k = length - 1; k > 0; k--)
  {
    snake_x[k] = snake_x[k - 1];
    snake_y[k] = snake_y[k - 1];
  }
  if(direction == left) snake_y[0]--;
  if(direction == right) snake_y[0]++;
  if(direction == up) snake_x[0]--;
  if(direction == down) snake_x[0]++;

}


void input()
{
  char ch;

  if (read(STDIN_FILENO, &ch, 1) > 0)
  {
    if (ch == 'w') { if (direction != down) direction = up; }
    else if (ch == 's') { if (direction != up) direction = down; }
    else if (ch == 'a') { if (direction != right) direction = left; }
    else if (ch == 'd') { if (direction != left) direction = right; }
  }
}

void collision()
{
  if(snake_x[0] < 0 || snake_x[0] >= height || snake_y[0] < 0 || snake_y[0] >= width)
    game_over = 1;
  for(int k = 1; k < length; k++)
    if(snake_x[0] == snake_x[k] && snake_y[0] == snake_y[k]) 
      game_over = 1;
}


void food_eating()
{
  if (snake_x[0] == food_x && snake_y[0] == food_y)
  {
    length++;
    score += 10;
    update_speed();
    // generate new food
    do {
      food_x = rand() % height;
      food_y = rand() % width;

      // check food not on snake
      int on_snake = 0;
      for (int k = 0; k < length; k++)
      {
        if (snake_x[k] == food_x && snake_y[k] == food_y)
        {
          on_snake = 1;
          break;
        }
      }

      if (!on_snake) break;

    } while (1);
  }
}


void update_speed()
{
    speed = 300000 - (length * 10000);

    if (speed < 50000)
        speed = 50000;
}


