#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>

#define RIGHT 'd'
#define LEFT 'a'
#define UP 'w'
#define DOWN 's'
#define FRUIT 'f'
#define HEAD 'h'

#define MAP_SIZE 25
#define CATCH_FRUIT 101
#define LOST_GAME 100
#define MOVE 99

// row = horizontal
// col = vertical
#define COL_SIZE 5
#define ROW_SIZE 5
#define MAX_FRUITS 2

int fruit_spawned = 0;


char map[COL_SIZE][ROW_SIZE] =
{
    {HEAD,0,0,0,0},
    {0,0,0,0,0},
    {0,0,0,0,0},
    {0,0,0,0,0},
    {0,0,0,0,0},
};

void change_map(int i, char c)
    {
    map[i / COL_SIZE][i % ROW_SIZE] = c;
    }

char get_cel(int i)
    {
    return map[i / COL_SIZE][i % ROW_SIZE];
    }

int get_pos(void)
    {
    for (int i = 0; i < MAP_SIZE; i ++)
        if (map[i / COL_SIZE][i % ROW_SIZE] == HEAD)
            return i;
    }

void printMap(void)
    {
    printf("----map----\n");
    for (int i = 0; i < MAP_SIZE; i++)
        {
        
        switch (map[i / COL_SIZE][i % ROW_SIZE])
            {
            case 0:
                write(1, ". ", 2);
                break ;
            case HEAD:
                write(1, "@ ", 2);
                break ;
            case LEFT:
            case RIGHT:
            case UP:
            case DOWN:
                write(1, "o ", 2);
                break ;
            case FRUIT:
                write(1, "F ", 2);
                break ;
            }
        if ((i+1) % ROW_SIZE == 0)
            write(1, "\n", 1);
        }
    }



int convert(char c)
    {
    switch(c)
        {
        case RIGHT:
            return 1;
        case LEFT:
            return -1;
        case UP:
            return -COL_SIZE;
        case DOWN:
            return COL_SIZE;
        default:
            printf("wtf\n");
            break ;
        }
    }


int spawnFruit(void)
    {
    int pos;
    if (fruit_spawned == MAX_FRUITS)
        return 0;
    for (int attempts = 0; attempts < MAP_SIZE; attempts++)
        {
        pos = rand() % MAP_SIZE;

        if (map[pos / COL_SIZE][pos % ROW_SIZE] == 0)
            {
            map[pos / COL_SIZE][pos % ROW_SIZE] = FRUIT;
            fruit_spawned += 1;
            return 1;
            }
        }
    return 0;
    }    

char getInput(void)
    {
    int pos = get_pos();
    int tmp;
    while (true)
        {
        tmp = pos;
        printf("Move:");
        char c = 0;
        c = getchar();
        switch(c)
            {
            case RIGHT:
                tmp += 1;
                if (tmp >= MAP_SIZE || (int)(tmp / ROW_SIZE) != (int)(pos / ROW_SIZE))
                    break ;
                return c;
            case LEFT:
                tmp -= 1;
                if (tmp < 0 || (int)(tmp / ROW_SIZE) != (int)(pos / ROW_SIZE))
                    break ;
                return c;
            case UP:
                tmp -= COL_SIZE;
                if (tmp < 0)
                    break ;
                return c;
            case DOWN:
                tmp += COL_SIZE;
                if (tmp >= MAP_SIZE)
                    break ;
                return c;
            default:
                printf("Not an option (%c %c %c %c)", UP, LEFT, DOWN, RIGHT);
                break ;
            }
        }
    }

int points_to(int from, int to)
{
    char c = get_cel(from);

    if (c == RIGHT && from + 1 == to) return 1;
    if (c == LEFT  && from - 1 == to) return 1;
    if (c == DOWN  && from + COL_SIZE == to) return 1;
    if (c == UP    && from - COL_SIZE == to) return 1;

    return 0;
}

int findTail(void)
{
    for (int i = 0; i < MAP_SIZE; i++)
    {
        char c = get_cel(i);

        if (c != RIGHT && c != LEFT && c != UP && c != DOWN)
            continue;

        int has_parent = 0;

        // check_left
        if (i % ROW_SIZE != 0)
            has_parent |= points_to(i - 1, i);

        // check_right
        if (i % ROW_SIZE != ROW_SIZE - 1)
            has_parent |= points_to(i + 1, i);

        // check_UP
        if (i / COL_SIZE > 0)
            has_parent |= points_to(i - COL_SIZE, i);

        // check_DOWN
        if (i / COL_SIZE < 4)
            has_parent |= points_to(i + COL_SIZE, i);

        if (!has_parent)
        {
            return i;
        }
    }
    return -1;
}

void removeTail(void)
    {
    change_map(findTail(), 0);
    }

void move(char c)
    {
    int index = 0;
    char tmp;
    int pos = get_pos();
    int flag = 0;
    int flag_tail = 0;
    tmp = get_cel(pos + convert(c));
    switch(tmp)
        {
        case RIGHT:
        case LEFT:
        case UP:
        case DOWN:
            if (findTail() != pos + convert(c))
                {
                flag = LOST_GAME;
                break ;
                }
            else
                {
                flag_tail = 1;
                }
        
        case 0:
            flag = MOVE;
            change_map(pos, c);
            change_map(pos + convert(c), HEAD);
            break ;
        case FRUIT:
            flag = CATCH_FRUIT;
            change_map(pos, c);
            change_map(pos + convert(c), HEAD);
            fruit_spawned -= 1;
            break ;
            
        default:
            printf("WHOOPSIE");
            break ;
        }

    switch(flag)
        {
        case LOST_GAME:
            printf("You ate yourself, whomp whomp\n");
            exit(1);
        case FRUIT:
            return ;
        
        case MOVE:
        
            if (flag_tail == 0)
                removeTail();
            break ;
        }
    }

int main(void)
    {
    char input = 0;
    srand(time(NULL)); 

    while (true)
        {
        if (spawnFruit() == 0)
            printf("Whoopsie daisy\n");
        printMap();
        
        input = getInput();
        move(input);
        }
    }
