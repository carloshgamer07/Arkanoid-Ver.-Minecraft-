#include <SFML/Graphics.hpp>
#include <time.h>
using namespace sf;

int main()
{
    srand(time(0));

    RenderWindow app(VideoMode(1280, 720), "Jogo - Arkanoid");
    app.setFramerateLimit(80);

    float startX = 30;
    float startY = 30;
    float usableWidth = 1000;
    float usableHeight = 450;

    int cols = 10;
    int rows = 4;

    float blockWidth = usableWidth / cols;
    float blockHeight = usableHeight / rows;



    Texture t1,t2,t3,t4;
    t1.loadFromFile("images/Terra.jpg");
    t2.loadFromFile("images/cherry-blossom-grove-in-minecraft.jpg");
    t3.loadFromFile("images/Eye_of_Ender_JE2_BE2.png");
    t4.loadFromFile("images/Oak_Trapdoor_JE4_BE2.png");

    Sprite sBackground(t2), sBall(t3), sPaddle(t4);
    sPaddle.setPosition(550,550);

    Sprite block[1000];

    int n=0;
    for (int i=0;i<cols;i++)
    for (int j=0;j<rows;j++)
      {
         block[n].setTexture(t1);
         block[n].setPosition(startX + (i * blockWidth), startY + (j * blockHeight));
         n++;
      }

    float dx=6, dy=5;
    float x=300, y=300;

    while (app.isOpen())
    {
       Event e;
       while (app.pollEvent(e))
       {
         if (e.type == Event::Closed)
             app.close();
       }

    x+=dx;
    for (int i=0;i<n;i++)
        if ( FloatRect(x+3,y+3,6,6).intersects(block[i].getGlobalBounds()) )
             {block[i].setPosition(-100,0); dx=-dx;}

    y+=dy;
    for (int i=0;i<n;i++)
        if ( FloatRect(x+3,y+3,6,6).intersects(block[i].getGlobalBounds()) )
             {block[i].setPosition(-100,0); dy=-dy;}

    if (x<0 || x>1280)  dx=-dx;
    if (y<0 || y>720)  dy=-dy;

    if (Keyboard::isKeyPressed(Keyboard::Right)) sPaddle.move(6,0);
    if (Keyboard::isKeyPressed(Keyboard::Left)) sPaddle.move(-6,0);

    if ( FloatRect(x,y,12,12).intersects(sPaddle.getGlobalBounds()) ) dy=-(rand()%5+2);

    sBall.setPosition(x,y);

    app.clear();
    app.draw(sBackground);
    app.draw(sBall);
    app.draw(sPaddle);

    for (int i=0;i<n;i++)
     app.draw(block[i]);

    app.display();
    }

  return 0;
}


