
#include "raylib.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SW 1000
#define SH 650
#define MAX_ORDERS 3
#define NODES 6

#define C(r,g,b) ((Color){r,g,b,255})

#define BG C(247,238,220)
#define FLOOR C(224,202,171)
#define DARK C(58,42,34)
#define WOOD C(133,83,49)
#define WOOD2 C(177,123,78)
#define CREAM C(255,248,231)
#define GREEN C(75,143,91)
#define RED C(197,75,65)
#define GOLD C(237,177,70)
#define BLUE C(91,139,183)

typedef enum {
    EMPTY, WAITING, CHOPPING, PREPPED, COOKING, READY
} OrderState;

typedef enum {
    BURGER, COFFEE, PIZZA
} Dish;

typedef struct {
    int table;
    Dish dish;
    OrderState state;
    int chops;
    int cookHits;
    int requiredHits;
    int quality;
    float patience;
    float burn;
} Order;

const char *dishNames[] = {
    "BURGER", "COFFEE", "PIZZA"
};

const Color dishColors[] = {
    RED, GOLD, BLUE
};

const Vector2 tables[3] = {
    {150,390},
    {420,390},
    {680,390}
};

const Vector2 nodes[NODES] = {
    {150,165},
    {400,165},
    {650,165},
    {150,390},
    {420,390},
    {680,390}
};

const Vector2 prepPos = {150,165};
const Vector2 stovePos = {400,165};
const Vector2 passPos = {650,165};

/* ---------------- UTILITY ---------------- */

float Distance(Vector2 a, Vector2 b)
{
    float dx = a.x-b.x;
    float dy = a.y-b.y;
    return sqrtf(dx*dx+dy*dy);
}

float ClampF(float x,float min,float max)
{
    if(x<min) return min;
    if(x>max) return max;
    return x;
}

/* ---------------- TIMING SETTINGS ---------------- */

float GetCookTarget(Dish dish)
{
    if(dish==COFFEE) return 0.50f;
    if(dish==BURGER) return 0.65f;
    return 0.35f;
}

float GetCookTolerance(Dish dish)
{
    if(dish==COFFEE) return 0.28f;
    if(dish==BURGER) return 0.25f;
    return 0.25f;
}

/* ---------------- MERGE SORT ---------------- */

void Merge(Order a[],int l,int m,int r)
{
    Order temp[MAX_ORDERS];
    int i=l,j=m+1,k=l;

    while(i<=m && j<=r) {
        if(a[i].patience<=a[j].patience)
            temp[k++]=a[i++];
        else
            temp[k++]=a[j++];
    }

    while(i<=m) temp[k++]=a[i++];
    while(j<=r) temp[k++]=a[j++];

    for(i=l;i<=r;i++)
        a[i]=temp[i];
}

void MergeSort(Order a[],int l,int r)
{
    if(l>=r) return;

    int m=(l+r)/2;

    MergeSort(a,l,m);
    MergeSort(a,m+1,r);
    Merge(a,l,m,r);
}

/* ---------------- PRIM'S MST ---------------- */

int PrimMST(int parent[])
{
    int used[NODES]={0};
    int key[NODES];

    for(int i=0;i<NODES;i++) {
        key[i]=1000000;
        parent[i]=-1;
    }

    key[0]=0;

    for(int c=0;c<NODES;c++) {

        int u=-1;

        for(int i=0;i<NODES;i++) {
            if(!used[i] &&
               (u==-1 || key[i]<key[u]))
                u=i;
        }

        if(u==-1) break;

        used[u]=1;

        for(int v=0;v<NODES;v++) {

            if(used[v] || u==v) continue;

            int w=(int)Distance(nodes[u],nodes[v]);

            if(w<key[v]) {
                key[v]=w;
                parent[v]=u;
            }
        }
    }

    int total=0;

    for(int i=1;i<NODES;i++)
        total+=key[i];

    return total;
}

/* ---------------- DECORATIONS ---------------- */

void DrawPlant(int x,int y,float t)
{
    DrawRectangle(x-14,y,28,22,WOOD);
    DrawRectangle(x-17,y+18,34,7,DARK);

    DrawLineEx(
        (Vector2){x,y},
        (Vector2){x,y-25},
        4,GREEN
    );

    DrawCircle(x-10+(int)(sinf(t)*2),
               y-17,10,GREEN);

    DrawCircle(x+10+(int)(sinf(t+1)*2),
               y-20,10,C(91,157,98));

    DrawCircle(x,y-33,11,C(105,169,103));
}

void DrawWindow(int x,int y)
{
    DrawRectangle(x,y,105,65,DARK);
    DrawRectangle(x+5,y+5,95,55,C(177,211,214));

    DrawLine(x+52,y+5,x+52,y+60,WHITE);
    DrawLine(x+5,y+32,x+100,y+32,WHITE);

    DrawRectangle(x-5,y+62,115,7,WOOD);
}

void DrawChair(int x,int y)
{
    DrawRectangleRounded(
        (Rectangle){x-15,y-12,30,30},
        0.2f,6,WOOD
    );

    DrawRectangle(x-13,y+12,26,6,DARK);
}

void DrawLamp(int x,int y,float t)
{
    DrawLine(x,y-12,x,y+8,DARK);
    DrawCircle(x,y+12,5,GOLD);

    DrawTriangle(
        (Vector2){x-18,y+15},
        (Vector2){x+18,y+15},
        (Vector2){x,y+32},
        C(236,210,155)
    );
}

/* ---------------- KITCHEN ---------------- */

void DrawKitchen(float t)
{
    DrawRectangleRounded(
        (Rectangle){35,90,735,130},
        0.08f,10,C(232,218,195)
    );

    DrawRectangleLinesEx(
        (Rectangle){35,90,735,130},
        4,WOOD
    );

    /* Preparation counter */

    DrawRectangleRounded(
        (Rectangle){55,108,190,95},
        0.1f,8,C(202,158,110)
    );

    DrawText("1. PREP STATION",75,116,16,DARK);

    DrawRectangleRounded(
        (Rectangle){90,150,120,38},
        0.12f,6,WOOD
    );

    DrawRectangle(105,160,23,18,GREEN);
    DrawCircle(155,169,10,RED);
    DrawCircle(185,169,9,GOLD);

    /* Stove */

    DrawRectangleRounded(
        (Rectangle){290,108,220,95},
        0.1f,8,C(207,169,139)
    );

    DrawText("2. COOKING STATION",310,116,16,DARK);

    DrawRectangleRounded(
        (Rectangle){325,150,150,38},
        0.1f,6,DARK
    );

    for(int i=0;i<3;i++) {
        DrawCircle(350+i*48,169,15,RED);
        DrawCircle(350+i*48,169,9,GOLD);
        DrawCircle(350+i*48,169,4,CREAM);
    }

    /* Food pass */

    DrawRectangleRounded(
        (Rectangle){555,108,195,95},
        0.1f,8,C(194,216,187)
    );

    DrawText("3. FOOD PASS",590,116,16,DARK);

    DrawRectangleRounded(
        (Rectangle){595,150,115,38},
        0.1f,6,WOOD
    );

    DrawCircle(652,169,15,CREAM);
    DrawCircle(652,169,8,GOLD);

    /* Shelf */

    DrawRectangle(65,96,165,7,WOOD);

    for(int i=0;i<4;i++) {
        DrawRectangle(73+i*39,70,24,25,
                      i%2?GREEN:GOLD);
    }

    /* Refrigerator */

    DrawRectangleRounded(
        (Rectangle){680,48,65,39},
        0.1f,5,WHITE
    );

    DrawRectangleLines(680,48,65,39,WOOD);
    DrawLine(712,50,712,85,WOOD);

    /* Steam */

    for(int i=0;i<3;i++) {
        float sy=146-sinf(t*3+i)*7;

        DrawCircle(
            350+i*48,(int)sy-15,
            4,C(255,255,255)
        );
    }
}

/* ---------------- TABLES ---------------- */

void DrawTable(int i,Order *o,float t)
{
    Vector2 p=tables[i];

    DrawEllipse(
        (int)p.x,(int)p.y+25,
        78,14,C(0,0,0)
    );

    DrawChair((int)p.x-65,(int)p.y);
    DrawChair((int)p.x+65,(int)p.y);

    DrawRectangleRounded(
        (Rectangle){p.x-58,p.y-28,116,72},
        0.16f,10,DARK
    );

    DrawRectangleRounded(
        (Rectangle){p.x-54,p.y-32,108,64},
        0.16f,10,WOOD2
    );

    DrawRectangleRounded(
        (Rectangle){p.x-49,p.y-27,98,54},
        0.15f,10,CREAM
    );

    DrawCircle((int)p.x-28,(int)p.y-10,4,GOLD);
    DrawCircle((int)p.x+28,(int)p.y-10,4,GOLD);

    DrawText(
        TextFormat("TABLE %d",i+1),
        (int)p.x-38,(int)p.y-4,15,DARK
    );

    if(o->state!=EMPTY) {

        /* Customer */

        DrawCircle(
            (int)p.x,(int)p.y-72,
            21,C(244,204,166)
        );

        DrawCircle(
            (int)p.x-7,(int)p.y-75,2,DARK
        );

        DrawCircle(
            (int)p.x+7,(int)p.y-75,2,DARK
        );

        DrawLine(
            (int)p.x-5,(int)p.y-64,
            (int)p.x+5,(int)p.y-64,DARK
        );

        DrawRectangleRounded(
            (Rectangle){p.x-49,p.y-125,98,25},
            0.3f,6,CREAM
        );

        DrawText(
            dishNames[o->dish],
            (int)p.x-39,(int)p.y-118,
            13,dishColors[o->dish]
        );

        /* Patience bar */

        DrawRectangle(
            (int)p.x-44,(int)p.y+48,88,8,DARK
        );

        float w=88*ClampF(o->patience/90,0,1);

        DrawRectangle(
            (int)p.x-44,(int)p.y+48,
            (int)w,8,
            o->patience<20?RED:GREEN
        );

        if(o->state==READY) {

            DrawCircle(
                (int)p.x+44,(int)p.y-110,
                10,GOLD
            );

            DrawText(
                "!",
                (int)p.x+40,(int)p.y-119,
                18,DARK
            );
        }
    }
}

/* ---------------- PLAYER ---------------- */

void DrawChef(Vector2 p,float anim,int carrying)
{
    int step=(int)(sinf(anim*13)*4);

    DrawEllipse(
        (int)p.x,(int)p.y+17,
        19,8,C(0,0,0)
    );

    DrawEllipse(
        (int)p.x-8,(int)p.y+13+step,
        8,5,DARK
    );

    DrawEllipse(
        (int)p.x+8,(int)p.y+13-step,
        8,5,DARK
    );

    DrawRectangleRounded(
        (Rectangle){p.x-13,p.y-8,26,25},
        0.3f,8,WHITE
    );

    DrawRectangle(
        (int)p.x-12,(int)p.y+5,
        24,10,GREEN
    );

    DrawLineEx(
        (Vector2){p.x-11,p.y-3},
        (Vector2){p.x-19,p.y+5+step},
        5,C(245,205,169)
    );

    DrawLineEx(
        (Vector2){p.x+11,p.y-3},
        (Vector2){p.x+19,p.y+5-step},
        5,C(245,205,169)
    );

    DrawCircle(
        (int)p.x,(int)p.y-18,
        13,C(246,207,172)
    );

    DrawCircle(
        (int)p.x-5,(int)p.y-20,2,DARK
    );

    DrawCircle(
        (int)p.x+5,(int)p.y-20,2,DARK
    );

    DrawRectangleRounded(
        (Rectangle){p.x-13,p.y-37,26,9},
        0.3f,5,WHITE
    );

    DrawCircle((int)p.x-7,(int)p.y-37,7,WHITE);
    DrawCircle((int)p.x+7,(int)p.y-37,7,WHITE);

    if(carrying>=0) {

        DrawCircle(
            (int)p.x+25,(int)p.y-10,
            13,dishColors[carrying]
        );

        DrawCircle(
            (int)p.x+25,(int)p.y-10,
            6,CREAM
        );
    }
}

/* ---------------- ORDER MANAGEMENT ---------------- */

void SpawnOrder(Order orders[])
{
    for(int i=0;i<MAX_ORDERS;i++) {

        if(orders[i].state==EMPTY) {

            orders[i].table=i;
            orders[i].dish=(Dish)(rand()%3);
            orders[i].state=WAITING;

            orders[i].patience=90;
            orders[i].burn=0;
            orders[i].chops=0;
            orders[i].cookHits=0;
            orders[i].quality=0;

            orders[i].requiredHits=
                orders[i].dish==COFFEE?1:
                orders[i].dish==BURGER?2:3;

            return;
        }
    }
}

/* ---------------- MESSAGE ---------------- */

void SetMessage(char message[],const char *text,float *timer)
{
    snprintf(message,100,"%s",text);
    *timer=2.2f;
}

/* ---------------- MAIN ---------------- */

int main(void)
{
    InitWindow(SW,SH,"RUSH HOUR CAFE - FINAL EDITION");
    SetTargetFPS(60);

    srand((unsigned int)time(NULL));

    Order orders[MAX_ORDERS]={0};

    Vector2 player={480,560};

    float gameTime=150;
    float spawnTimer=1.5f;
    float animation=0;
    float messageTimer=3;
    float meterTime=0;
    float decorationTime=0;

    int selected=0;
    int carrying=-1;
    int score=0;
    int combo=0;
    int bestCombo=0;
    int showMST=0;
    int gameOver=0;
    int mstCost=0;
    int parent[NODES];

    char message[100]="WELCOME TO RUSH HOUR CAFE!";

    mstCost=PrimMST(parent);

    while(!WindowShouldClose()) {

        float dt=GetFrameTime();

        decorationTime+=dt;

        /* SLOWER TIMING METER */

        meterTime+=dt*1.0f;

        float meter=(sinf(meterTime)+1.0f)/2.0f;

        if(!gameOver) {

            gameTime-=dt;

            if(gameTime<=0) {
                gameTime=0;
                gameOver=1;
            }

            /* Spawn customers */

            spawnTimer-=dt;

            if(spawnTimer<=0) {
                SpawnOrder(orders);
                spawnTimer=6.5f;
            }

            /* Selection */

            if(IsKeyPressed(KEY_ONE)) selected=0;
            if(IsKeyPressed(KEY_TWO)) selected=1;
            if(IsKeyPressed(KEY_THREE)) selected=2;

            if(IsKeyPressed(KEY_P))
                showMST=!showMST;

            /* Movement */

            Vector2 dir={0,0};

            if(IsKeyDown(KEY_W)||IsKeyDown(KEY_UP))
                dir.y--;

            if(IsKeyDown(KEY_S)||IsKeyDown(KEY_DOWN))
                dir.y++;

            if(IsKeyDown(KEY_A)||IsKeyDown(KEY_LEFT))
                dir.x--;

            if(IsKeyDown(KEY_D)||IsKeyDown(KEY_RIGHT))
                dir.x++;

            if(dir.x!=0||dir.y!=0) {

                float len=sqrtf(dir.x*dir.x+dir.y*dir.y);

                dir.x/=len;
                dir.y/=len;

                player.x+=dir.x*245*dt;
                player.y+=dir.y*245*dt;

                animation+=dt;
            }

            player.x=ClampF(player.x,35,765);
            player.y=ClampF(player.y,215,585);

            /* Order updates */

            for(int i=0;i<MAX_ORDERS;i++) {

                Order *o=&orders[i];

                if(o->state==EMPTY) continue;

                o->patience-=dt;

                if(o->state==READY) {

                    o->burn-=dt;

                    if(o->burn<=0) {

                        if(carrying==i)
                            carrying=-1;

                        o->state=EMPTY;

                        combo=0;

                        score=score>=10?score-10:0;

                        SetMessage(
                            message,
                            "FOOD BURNED! -10 POINTS!",
                            &messageTimer
                        );
                    }
                }

                if(o->patience<=0) {

                    if(carrying==i)
                        carrying=-1;

                    o->state=EMPTY;

                    combo=0;

                    score=score>=5?score-5:0;

                    SetMessage(
                        message,
                        "CUSTOMER LEFT! -5 POINTS!",
                        &messageTimer
                    );
                }
            }

            /* SPACE ACTION */

            if(IsKeyPressed(KEY_SPACE)) {

                Order *o=&orders[selected];

                /* PREPARATION */

                if(Distance(player,prepPos)<115) {

                    if(o->state==WAITING ||
                       o->state==CHOPPING) {

                        o->state=CHOPPING;

                        /* EASIER CHOPPING TIMING */

                        if(meter>=0.25f && meter<=0.75f) {

                            o->chops++;

                            o->quality+=10;

                            snprintf(
                                message,sizeof(message),
                                "PERFECT CHOP! %d/3",
                                o->chops
                            );

                            messageTimer=1.5f;

                            if(o->chops>=3) {

                                o->state=PREPPED;

                                SetMessage(
                                    message,
                                    "INGREDIENTS READY! GO TO STOVE!",
                                    &messageTimer
                                );
                            }
                        }
                        else {

                            SetMessage(
                                message,
                                "MISSED! TRY AGAIN!",
                                &messageTimer
                            );
                        }
                    }
                    else {
                        SetMessage(
                            message,
                            "SELECT AN ORDER TO PREPARE!",
                            &messageTimer
                        );
                    }
                }

                /* COOKING */

                else if(Distance(player,stovePos)<115) {

                    if(o->state==PREPPED) {

                        o->state=COOKING;
                        o->cookHits=0;

                        SetMessage(
                            message,
                            "COOKING! HIT THE GREEN ZONE!",
                            &messageTimer
                        );
                    }

                    else if(o->state==COOKING) {

                        float target=GetCookTarget(o->dish);
                        float tolerance=GetCookTolerance(o->dish);

                        if(fabsf(meter-target)<=tolerance) {

                            o->cookHits++;
                            o->quality+=20;

                            snprintf(
                                message,sizeof(message),
                                "PERFECT COOK! %d/%d",
                                o->cookHits,
                                o->requiredHits
                            );

                            messageTimer=1.5f;

                            if(o->cookHits>=o->requiredHits) {

                                o->state=READY;
                                o->burn=15;

                                SetMessage(
                                    message,
                                    "FOOD READY! COLLECT IT!",
                                    &messageTimer
                                );
                            }
                        }
                        else {

                            if(o->quality>0)
                                o->quality-=5;

                            SetMessage(
                                message,
                                "WRONG TIMING! TRY AGAIN!",
                                &messageTimer
                            );
                        }
                    }

                    else {
                        SetMessage(
                            message,
                            "PREPARE INGREDIENTS FIRST!",
                            &messageTimer
                        );
                    }
                }

                /* FOOD PASS */

                else if(Distance(player,passPos)<115) {

                    if(carrying<0 && o->state==READY) {

                        carrying=selected;

                        SetMessage(
                            message,
                            "FOOD COLLECTED! DELIVER IT!",
                            &messageTimer
                        );
                    }
                    else if(carrying>=0) {

                        SetMessage(
                            message,
                            "YOUR TRAY IS ALREADY FULL!",
                            &messageTimer
                        );
                    }
                    else {
                        SetMessage(
                            message,
                            "FOOD IS NOT READY YET!",
                            &messageTimer
                        );
                    }
                }
                else {

                    SetMessage(
                        message,
                        "MOVE CLOSER TO A KITCHEN STATION!",
                        &messageTimer
                    );
                }
            }

            /* SERVING */

            if(IsKeyPressed(KEY_F)) {

                if(carrying>=0) {

                    int t=carrying;

                    if(Distance(player,tables[t])<110 &&
                       orders[t].state==READY) {

                        int bonus=
                            orders[t].patience>60?15:
                            orders[t].patience>30?10:5;

                        int qualityBonus=
                            orders[t].quality/10;

                        int earned=
                            20+bonus+qualityBonus+combo*3;

                        score+=earned;

                        combo++;

                        if(combo>bestCombo)
                            bestCombo=combo;

                        orders[t].state=EMPTY;

                        carrying=-1;

                        snprintf(
                            message,sizeof(message),
                            "GREAT SERVICE! +%d POINTS!",
                            earned
                        );

                        messageTimer=2;
                    }
                    else {

                        snprintf(
                            message,sizeof(message),
                            "DELIVER TO TABLE %d!",
                            t+1
                        );

                        messageTimer=2;
                    }
                }
                else {

                    SetMessage(
                        message,
                        "COLLECT FOOD FROM THE FOOD PASS!",
                        &messageTimer
                    );
                }
            }

            if(messageTimer>0)
                messageTimer-=dt;
        }

        /* RESTART */

        else if(IsKeyPressed(KEY_R)) {

            for(int i=0;i<MAX_ORDERS;i++)
                orders[i].state=EMPTY;

            player=(Vector2){480,560};

            gameTime=150;
            spawnTimer=1.5f;
            meterTime=0;
            score=0;
            combo=0;
            bestCombo=0;
            carrying=-1;
            selected=0;
            gameOver=0;
            messageTimer=0;
        }

        /* ---------------- DRAW ---------------- */

        BeginDrawing();

        ClearBackground(BG);

        /* Main cafe floor */

        DrawRectangle(18,18,964,614,FLOOR);

        /* Floor pattern */

        for(int y=25;y<625;y+=35) {
            DrawLine(
                25,y,975,y,
                C(198,172,140)
            );
        }

        for(int x=30;x<780;x+=70) {
            DrawLine(
                x,225,x,610,
                C(201,176,145)
            );
        }

        /* Walls */

        DrawRectangle(18,18,964,12,DARK);
        DrawRectangle(18,18,12,614,DARK);
        DrawRectangle(970,18,12,614,DARK);
        DrawRectangle(18,620,964,12,DARK);

        /* HEADER */

        DrawRectangleRounded(
            (Rectangle){28,25,744,48},
            0.15f,8,DARK
        );

        DrawText(
            "RUSH HOUR CAFE",
            45,34,25,CREAM
        );

        DrawText(
            "COOK FAST. SERVE SMART.",
            475,42,13,GOLD
        );

        /* WINDOW */

        DrawWindow(315,245);

        /* Kitchen */

        DrawKitchen(decorationTime);

        /* Decorations */

        DrawPlant(43,285,decorationTime);
        DrawPlant(750,285,decorationTime);
        DrawPlant(745,550,decorationTime);
        DrawPlant(45,570,decorationTime);

        DrawLamp(280,270,decorationTime);
        DrawLamp(550,270,decorationTime);

        /* MST */

        if(showMST) {

            for(int i=1;i<NODES;i++) {

                if(parent[i]>=0) {

                    DrawLineEx(
                        nodes[i],
                        nodes[parent[i]],
                        4,GREEN
                    );
                }
            }
        }

        /* Tables */

        for(int i=0;i<MAX_ORDERS;i++) {
            DrawTable(i,&orders[i],decorationTime);
        }

        /* Player */

        if(!gameOver) {
            DrawChef(player,animation,carrying);
        }

        /* Entrance */

        DrawRectangleRounded(
            (Rectangle){450,565,120,27},
            0.2f,6,GREEN
        );

        DrawText(
            "ENTRANCE",
            473,572,14,WHITE
        );

        /* ---------------- RIGHT BOARD ---------------- */

        DrawRectangleRounded(
            (Rectangle){785,25,180,600},
            0.05f,8,CREAM
        );

        DrawRectangleLinesEx(
            (Rectangle){785,25,180,600},
            3,WOOD
        );

        DrawText(
            "ORDER BOARD",
            802,43,19,DARK
        );

        DrawLine(800,70,950,70,WOOD);

        DrawText(
            "SELECT TABLE: 1 / 2 / 3",
            800,79,11,WOOD
        );

        /* Sort active orders */

        Order sorted[MAX_ORDERS];
        int count=0;

        for(int i=0;i<MAX_ORDERS;i++) {

            if(orders[i].state!=EMPTY)
                sorted[count++]=orders[i];
        }

        if(count>1)
            MergeSort(sorted,0,count-1);

        for(int i=0;i<count;i++) {

            int y=103+i*75;

            DrawRectangleRounded(
                (Rectangle){798,(float)y,154,65},
                0.12f,6,
                i==0?C(250,225,197):C(238,229,210)
            );

            DrawText(
                TextFormat(
                    "TABLE %d",
                    sorted[i].table+1
                ),
                808,y+6,14,DARK
            );

            DrawText(
                dishNames[sorted[i].dish],
                808,y+27,13,
                dishColors[sorted[i].dish]
            );

            DrawText(
                TextFormat(
                    "%.0fs",
                    sorted[i].patience
                ),
                908,y+27,12,RED
            );

            DrawText(
                sorted[i].state==WAITING?"WAITING":
                sorted[i].state==CHOPPING?"CHOPPING":
                sorted[i].state==PREPPED?"PREPPED":
                sorted[i].state==COOKING?"COOKING":
                "READY",
                808,y+45,10,GREEN
            );
        }

        DrawLine(800,337,950,337,WOOD);

        DrawText(
            TextFormat("SCORE: %d",score),
            802,350,18,GREEN
        );

        DrawText(
            TextFormat("COMBO: x%d",combo),
            802,378,17,GOLD
        );

        DrawText(
            TextFormat("TIME: %.0f",gameTime),
            802,406,17,DARK
        );

        DrawText(
            TextFormat("MST COST: %d",mstCost),
            802,434,13,GREEN
        );

        DrawText(
            showMST?"MST: ON [P]":"MST: OFF [P]",
            802,457,12,WOOD
        );

        DrawLine(800,480,950,480,WOOD);

        DrawText("YOUR TRAY",802,491,12,DARK);

        DrawText(
            carrying<0?"EMPTY":
            dishNames[orders[carrying].dish],
            802,511,15,
            carrying<0?WOOD:dishColors[orders[carrying].dish]
        );

        DrawText(
            TextFormat("SELECTED: %d",selected+1),
            802,540,12,DARK
        );

        /* ---------------- TIMING METER ---------------- */

        float greenStart=0.25f;
        float greenEnd=0.75f;

        if(orders[selected].state==COOKING) {

            float target=GetCookTarget(orders[selected].dish);
            float tolerance=GetCookTolerance(orders[selected].dish);

            greenStart=ClampF(target-tolerance,0,1);
            greenEnd=ClampF(target+tolerance,0,1);
        }

        DrawText("TIMING METER",802,564,11,WOOD);

        DrawRectangle(802,583,148,14,DARK);

        DrawRectangle(
            802+(int)(148*greenStart),
            583,
            (int)(148*(greenEnd-greenStart)),
            14,
            GREEN
        );

        int markerX=802+(int)(148*meter);

        DrawRectangle(
            markerX-2,579,4,22,
            RED
        );

        DrawCircle(
            markerX,578,4,GOLD
        );

        /* ---------------- MESSAGE ---------------- */

        if(messageTimer>0 && !gameOver) {

            DrawRectangleRounded(
                (Rectangle){220,610,530,28},
                0.2f,6,CREAM
            );

            DrawRectangleLines(
                220,610,530,28,WOOD
            );

            DrawText(
                message,230,617,13,DARK
            );
        }

        /* BOTTOM CONTROLS */

        DrawRectangle(
            25,585,750,23,
            CREAM
        );

        DrawText(
            "WASD: MOVE | SPACE: ACTION | F: SERVE | 1-3: SELECT | P: MST",
            35,591,11,DARK
        );

        /* GAME OVER */

        if(gameOver) {

            DrawRectangle(
                18,18,964,614,
                C(35,28,24)
            );

            DrawRectangleRounded(
                (Rectangle){240,155,520,335},
                0.08f,10,CREAM
            );

            DrawRectangleLinesEx(
                (Rectangle){240,155,520,335},
                4,WOOD
            );

            DrawText(
                "SHIFT COMPLETE!",
                330,205,35,DARK
            );

            DrawText(
                TextFormat("FINAL SCORE: %d",score),
                355,285,25,GREEN
            );

            DrawText(
                TextFormat("BEST COMBO: x%d",bestCombo),
                370,330,20,GOLD
            );

            DrawText(
                "THANK YOU FOR PLAYING!",
                350,375,17,WOOD
            );

            DrawText(
                "PRESS R TO PLAY AGAIN",
                350,430,18,RED
            );
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
