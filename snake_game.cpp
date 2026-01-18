#include <iostream>
#include <conio.h>
#include <cstdlib>
#include <ctime>
#include <windows.h>
using namespace std;

bool gameOver;
const int width = 20;
const int height = 20;
int x, y, fruitX, fruitY, score;
int tailX[100], tailY[100];
int ntail;

enum eDirection
{
   STOP = 0,
   LEFT,
   RIGHT,
   UP,
   DOWN
};
eDirection dir;

void Setup()
{
   srand(time(0));
   gameOver = false;
   dir = STOP;
   x = width / 2;
   y = height / 2;
   score = 0;
   ntail = 0;

   do
   {
      fruitX = rand() % (width - 2) + 1;
      fruitY = rand() % (height - 2) + 1;
   } while (fruitX == x && fruitY == y);
}

void Draw()
{
   system("cls");

   for (int i = 0; i < width + 2; i++)
      cout << "#";
   cout << endl;

   for (int i = 0; i < height; i++)
   {
      for (int j = 0; j < width; j++)
      {
         if (j == 0)
            cout << "#";

         if (i == y && j == x)
            cout << "H";
         else if (i == fruitY && j == fruitX)
            cout << "F";
         else
         {
            bool print = false;
            for (int k = 0; k < ntail; k++)
            {
               if (tailX[k] == j && tailY[k] == i)
               {
                  cout << "o";
                  print = true;
                  break;
               }
            }
            if (!print)
               cout << " ";
         }

         if (j == width - 1)
            cout << "#";
      }
      cout << endl;
   }

   for (int i = 0; i < width + 2; i++)
      cout << "#";
   cout << endl;

   cout << "Score: " << score << endl;
}

void Input()
{
   if (_kbhit())
   {
      switch (_getch())
      {
      case 'a':
         dir = LEFT;
         break;
      case 'w':
         dir = UP;
         break;
      case 's':
         dir = DOWN;
         break;
      case 'd':
         dir = RIGHT;
         break;
      case 'x':
         gameOver = true;
         break;
      }
   }
}

void Logic()
{
   int prevX = tailX[0];
   int prevY = tailY[0];
   int prevX2, prevY2;

   for (int i = 1; i < ntail; i++)
   {
      prevX2 = tailX[i];
      prevY2 = tailY[i];
      tailX[i] = prevX;
      tailY[i] = prevY;
      prevX = prevX2;
      prevY = prevY2;
   }

   if (ntail > 0)
   {
      tailX[0] = x;
      tailY[0] = y;
   }

   switch (dir)
   {
   case LEFT:
      x--;
      break;
   case RIGHT:
      x++;
      break;
   case UP:
      y--;
      break;
   case DOWN:
      y++;
      break;
   default:
      break;
   }

   if (x >= width || x < 0 || y >= height || y < 0)
      gameOver = true;

   for (int i = 0; i < ntail; i++)
   {
      if (tailX[i] == x && tailY[i] == y)
         gameOver = true;
   }

   if (x == fruitX && y == fruitY)
   {
      score += 10;
      do
      {
         fruitX = rand() % (width - 2) + 1;
         fruitY = rand() % (height - 2) + 1;
      } while (fruitX == x && fruitY == y);

      ntail++;
   }
}

int main()
{
   Setup();
   while (!gameOver)
   {
      Draw();
      Input();
      Logic();
      Sleep(150); // 120 milliseconds = slower snake
   }
   return 0;
}
