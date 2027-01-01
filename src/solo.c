/* Four Swords GBA solo engine. Own code; behaviour modelled on the DS version. */
#include "region.h"
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef short s16; typedef int s32;
#define R8(a)  (*(volatile u8 *)(a))
#define R16(a) (*(volatile u16 *)(a))
#define R32(a) (*(volatile u32 *)(a))

enum { KA=1, KB=2, KSEL=4, KSTART=8, KRIGHT=16, KLEFT=32, KUP=64, KDOWN=128, KR=256, KL=512, KIDLE=0x400, KDIR=0xF0 };

typedef struct Ent {            /* game object */
    struct Ent *prev, *next;
    u8 kind, id, type, type2; s32 speed, zvel;
    u8 action, sub, _16, timer, subtimer, _19[0x29-0x19], frame, facing, dir;   /* 14..2b */
    u16 walls; u8 _2e, _2f; u16 xl; s16 x; u16 yl; s16 y; s32 z;                /* 2c..3b */
    u8 _3c, iframes, _3e[4], knock, _43, _44, health, _46, _47;                 /* 3c..47 */
    void *hitbox; struct Ent *touched; u16 layer, _52; struct Ent *parent, *child;
    u8 _5c[0x6c-0x5c]; struct Ent *held; u8 _70[0x10];
} Ent;
typedef struct {                /* one Link */
    u8 _0, _1, jump, shield, attack, hold, push, bind; u16 motion; u8 moveLock, faceLock, state, inDir, _e, _f;
    u8 _10, _11, floor, _13, floorIgnore, _15[30-21], hit, _1f[0x26-0x1f], swim, _27; Ent *e; Ent *weapon;
    u8 _30[6]; u16 status; u8 _38[4], call, _3d, _3e, yoff; u32 cells[16]; u8 _80[12]; s16 vx, vy;
} Link;
_Static_assert(sizeof(Ent)==0x80 && __builtin_offsetof(Ent,x)==0x32 && __builtin_offsetof(Ent,layer)==0x50 && __builtin_offsetof(Ent,held)==0x6c, "Ent");
_Static_assert(sizeof(Link)==0x90 && __builtin_offsetof(Link,e)==0x28 && __builtin_offsetof(Link,status)==0x36 && __builtin_offsetof(Link,vx)==0x8c, "Link");

#define LINKS ((Link *)A_PLAYERS)
#define HELD  ((volatile u16 *)A_HELD)
#define NEW   ((volatile u16 *)A_NEW)

enum { TRAIL=32 };
typedef struct {
    u16 phys, prevOut[2];
    u8 lead;                    /* controlled Link: 0 green, 1 partner */
    u8 together;
    u8 lTime, selTime, selTap;
    u8 from, grip, stuck, assist, assistSide, swing, lastHold, ready;
    u8 hp[2], head, count;
    s16 lastX, lastY;
    struct { s16 x, y; } trail[TRAIL];
    u8 icon[2];
    u8 colour;                  /* partner: 0 red, 1 blue, 2 purple */
    u16 raw; u8 redraw, grab;
    u8 tagLead, sit, ringOk, ringFor;
    u8 nut, floorLead; u16 floors; u8 brk[8];
    u32 redPal[8], ringSum;
} State;
#define S (*(State *)A_STATE)
#define FLOORS ((volatile u16 *)(A_STATE+0x180))      /* coloured floor cells: owner<<12 | cell */
enum { MAXFLOORS=0x270/2 };
#define SOLO (R32(A_MODE)==SOLOMAGIC)                /* otherwise everything runs as in the original game */
int isSolo(void){ return SOLO; }
_Static_assert(sizeof(State)<=0x180,"State");

static const s8 DX[4]={0,1,0,-1}, DY[4]={-1,0,1,0};
static const u16 DK[4]={KUP,KRIGHT,KDOWN,KLEFT};
static inline int iabs(int v){return v<0?-v:v;}

static void sound(u32 id){ ((void(*)(u32))F_SOUND)(id); }

static int canAct(Link *l){     /* not falling, jumping, carried, dying or warping */
    u8 a=l->e->action;
    return !(a==2||a==3||a==6||a==0xa||a==0xf||a==0x11||a==0x12) && !l->jump && !(l->hit&0xa0) && l->e->health;
}
static int canWarp(Link *l,Link *p){
    return canAct(l)&&canAct(p)&&!((l->status|p->status)&0x1341)&&!(p->hit&0x40)&&!(p->status&0x1000)&&!p->hold&&!l->swim;
}
static void trailReset(void){ S.head=S.count=0; S.stuck=0; S.assist=0; }

static void warpPartner(Link *l,Link *p){
    Ent *a=l->e,*b=p->e;
    b->xl=a->xl; b->x=a->x; b->yl=a->yl; b->y=a->y; b->z=a->z; b->layer=a->layer; b->facing=a->facing;
    b->knock=0; p->vx=p->vy=0; p->swim=0; trailReset();
}

static u16 steer(Ent *e,int tx,int ty,int tol){
    int dx=tx-e->x, dy=ty-e->y; u16 k=0;
    if(dx>tol)k|=KRIGHT; else if(dx<-tol)k|=KLEFT;
    if(dy>tol)k|=KDOWN; else if(dy<-tol)k|=KUP;
    return k;
}

static Ent *findPart(int id,int type,Ent *near,int range){
    Ent *e=(Ent *)A_ENTITIES, *best=0; int i,bd=range;
    for(i=0;i<128;i++,e++){
        if(!e->next||e->kind!=3||e->id!=id||e->type!=type)continue;
        int d=iabs(e->x-near->x)+iabs(e->y-near->y);
        if(d<bd){bd=d;best=e;}
    }
    return best;
}

#define B8(e,o) (((volatile u8 *)(e))[o])
#define BP(e,o) (*(Ent *volatile *)((u8 *)(e)+(o)))
#define ALIVE(e,k,i) ((e)->next&&(e)->kind==(k)&&(e)->id==(i))

/* the plant boss: the lever this Link holds, and the lever that must be pulled with it */
static Ent *heldLever(int who){
    Ent *e=(Ent *)A_ENTITIES; int i;
    for(i=0;i<128;i++,e++) if(ALIVE(e,3,0x2c)&&e->type==1&&e->action==2&&e->type2==who) return e;
    return 0;
}
static Ent *otherLever(Ent *a){
    Ent *e=(Ent *)A_ENTITIES; int i;
    for(i=0;i<128;i++,e++) if(e!=a&&ALIVE(e,3,0x2c)&&e->type==1&&BP(e,0x7c)==BP(a,0x7c)) return e;
    return 0;
}
/* something both Links should strike together. Returns 0, or 1 + the side the partner should take
   (1: right of the leader, 3: left, -1: any side) */
static int strikeTogether(Ent *a){
    Ent *e=(Ent *)A_ENTITIES, *h; int i,j;
    for(i=0;i<128;i++,e++){
        int d=iabs(e->x-a->x)>iabs(e->y-a->y)?iabs(e->x-a->x):iabs(e->y-a->y);
        if(ALIVE(e,3,0x08)&&e->action==3&&d<=32) return -1;      /* lit bomb enemy */
        if(ALIVE(e,6,0x25)&&e->health&&d<=32) return -1;         /* barrier that takes many blows */
        if(!(ALIVE(e,3,0x30)&&e->type==0&&e->action==0xb&&d<=56)) continue;
        /* Vaati's arm: the two halves must be cut in the same frame, each by the Link of its colour */
        for(j=0,h=(Ent *)A_ENTITIES;j<128;j++,h++)
            if(ALIVE(h,3,0x30)&&h->type==2&&h->child==e) return 1+((B8(h,0x1e)>>4)-7==S.lead?3:1);
    }
    return 0;
}

/* the map cell in front of a point is part of a large block (2x2 cells and more) or a large rock */
static int bigAt(Ent *a,int x,int y,int f){
    u8 *m=((u8 *(*)(u32))F_BGBUF)(a->layer); u32 c, t, kind;
    x+=DX[f]*12; y+=DY[f]*12;
    c=((x-R16(A_MAPORG))>>4&0x3f)|((y-R16(A_MAPORG+2))>>4&0x3f)<<6;
    t=((u16 *)(m+4))[c]; if(t>=0x800) return 0;
    kind=((u16 *)(m+0x5004))[t];
    return (kind>=0x13a&&kind<=0x147)||(kind>=0xea&&kind<0x107);
}

/* the rail cart for two: both must board, one on each seat, and then pump in turn with A */
static u16 cartPartner(Link *l,Link *p,u16 phys){
    Ent *e=(Ent *)A_ENTITIES,*a=l->e,*b=p->e; int i,hz,s,side,tx,ty,f;
    if(p->status&0x1000) return phys&(KA|KDIR);
    if(l->jump||p->jump) return 0;
    for(i=0;;i++,e++){ if(i==128) return 0; if(e->next&&e->kind==6&&e->id==0x53&&e->type2==0&&(e->timer==S.lead||e->subtimer==S.lead)) break; }
    S.grip=1;
    hz=e->facing&3; side=S.assistSide?-1:1;
    s=hz?(a->x<e->x?1:-1):(a->y<e->y?1:-1);
    tx=e->x+(hz?s*8:side*22); ty=e->y+(hz?side*22:s*8);
    f=hz?(side>0?0:2):(side>0?3:1);                                 /* towards the cart */
    if(S.grab<100){                                                 /* walk to the free seat; 100: there, get on */
        u16 k=steer(b,tx,ty,2);
        if(!k) S.grab=100;
        else if(++S.assist>45){ b->x=tx; b->y=ty; b->layer=a->layer; S.grab=100; }
        else return k;
    }
    b->facing=f*2;
    if(++S.grab>150){ S.grab=0; S.assist=0; S.assistSide^=1; }      /* not from here: try the other side */
    return DK[f];
}

/* keys for the partner while it walks with the leader */
static u16 follow(Link *l,Link *p,u16 phys){
    Ent *a=l->e,*b=p->e; int f=(a->facing>>1)&3, i;
    if(b->action==0xd) return (S.prevOut[S.lead^1]&KLEFT)?KRIGHT:KLEFT;    /* frozen: struggle free */
    if(l->status&0x1000) return cartPartner(l,p,phys);
    if(p->status&0x1000) return DK[(b->facing>>1&3)^2];                    /* leader got off: follow */
    /* something to pull apart: take the other end */
    if(l->hold==2){
        Ent *lv=heldLever(S.lead), *ot=lv?otherLever(lv):0;
        if(ot){
            int side=B8(ot,0x75)!=0;            /* 0: left lever, pulled left; 1: right lever, pulled right */
            u16 in=side?KLEFT:KRIGHT, out=side?KRIGHT:KLEFT, away=(a->facing>>1)==1?KLEFT:KRIGHT;
            int tx=ot->x+(side?13:-13);
            S.grip=1;
            if(p->hold==2) return KR|((phys&away)?out:0);
            u16 k=steer(b,tx,ot->y,1);
            if(k&&++S.assist>50){ b->x=tx; b->y=ot->y; S.assist=1; k=0; }
            if(!k){ b->facing=side?6:2; return KR|in; }
            return k;
        }
        Ent *body=findPart(0xe,2,a,48);
        if(body&&(f&1)&&(p->hold==2||(iabs(a->x-b->x)<=0x30&&iabs(a->y-b->y)<=0x30))){
            u16 in=DK[f^2], out=DK[f];
            if(iabs(b->y-a->y)<4) S.grip=1;
            if(p->hold==2) return KR|((phys&DK[f^2])?out:0);
            u16 k=steer(b,2*body->x-a->x,a->y,1);
            /* like the DS: a partner that cannot get there is put there */
            if(k&&++S.assist>50){ b->x=2*body->x-a->x; b->y=a->y; S.assist=1; k=0; }
            if(!k){ b->facing=(f^2)<<1; return KR|in; }
            /* go around the enemy rather than through it */
            if(iabs(b->y-a->y)<14&&((b->x<body->x)==(a->x<body->x))) return b->y<a->y?KUP:KDOWN;
            if((b->x<body->x)==(a->x<body->x)) return k&(KLEFT|KRIGHT);
            return k;
        }
    }
    /* leader carries the enemy that must be cut in the air: stand opposite, face it, and keep swinging once it flies */
    if(l->hold>=3&&a->held&&a->held->child&&a->held->child->kind==3&&a->held->child->id==0x17){
        Ent *n=a->held->child; u16 k;
        if(n->action==3) S.swing=50; else S.swing=0;
        S.lastHold=1;
        if(!S.swing){
            k=steer(b,a->x+DX[f]*72,a->y+DY[f]*72,3);
            if(!k||(b->x==S.lastX&&b->y==S.lastY)) b->facing=(f^2)<<1;
            S.lastX=b->x; S.lastY=b->y;
            return k;
        }
    }
    else if(S.lastHold){ S.lastHold=0; S.swing=50; }
    if(S.swing){
        S.swing--; trailReset(); b->facing=(f^2)<<1;
        return !p->attack&&!(S.prevOut[S.lead^1]&KB)?KB:0;
    }
    { int st=strikeTogether(a);
      if(st){
        int side=st>0?st-1:(f+1+(S.assistSide?2:0))&3;
        u16 k=steer(b,a->x+DX[side]*16,a->y+DY[side]*16,1);
        if(k&&st<0&&++S.assist>30){ S.assistSide^=1; S.assist=1; }
        if(!k||iabs(a->x-b->x)+iabs(a->y-b->y)<26){ b->facing=a->facing; if(phys&KB) k=0; k|=phys&KB; }
        return k;
      }
    }
    /* leader grips or pushes something: stand beside and do the same */
    int big=(l->hold==1||B8(l,0x35)!=0xff)&&bigAt(a,a->x,a->y,f);
    if(big||l->hold==1||(l->push&0x7f)||(l->hold==4&&p->hold)){
        int side=(f+1+(S.assistSide?2:0))&3; S.grip=1;
        if(big&&!p->hold) for(i=1;i<4;i+=2) if(bigAt(a,a->x+DX[(f+i)&3]*16,a->y+DY[(f+i)&3]*16,f)){ side=(f+i)&3; break; }
        if(S.assist<200)S.assist++; else S.assist=42;
        if(p->hold||(b->facing==a->facing&&iabs(b->x-a->x-DX[side]*16)<=2&&iabs(b->y-a->y-DY[side]*16)<=2)){
            b->facing=p->hold?b->facing:a->facing;
            if(l->hold==1&&!p->hold){                     /* step right up to it, grab, and let go if that failed */
                if(++S.grab>60) S.grab=0;
                return S.grab<16?(S.grab<8?0:DK[f]):KR;
            }
            return phys&(KDIR|KR);
        }
        if(S.assist==40){ S.assistSide^=1; S.assist=1; }
        u16 k=steer(b,a->x+DX[side]*16,a->y+DY[side]*16,1);
        if(!k){ b->facing=a->facing; k=l->hold==1?0:phys&(KDIR|KR); S.grab=8; }
        return k;
    }
    if(S.assist){ trailReset(); }
    /* walk in the leader's footsteps */
    if(S.count&&iabs(a->x-S.trail[S.head].x)+iabs(a->y-S.trail[S.head].y)>20) trailReset();   /* leader was moved */
    if(!S.count||iabs(a->x-S.trail[S.head].x)+iabs(a->y-S.trail[S.head].y)>=2){
        S.head=(S.head+1)%TRAIL; S.trail[S.head].x=a->x; S.trail[S.head].y=a->y;
        if(S.count<TRAIL)S.count++;
    }
    { int far=iabs(a->x-b->x)+iabs(a->y-b->y), dist=0, tx=b->x, ty=b->y, k=S.head;
      if(far<14) { S.stuck=0; return 0; }
      for(i=1;i<S.count;i++){ int n=(k+TRAIL-1)%TRAIL;
        dist+=iabs(S.trail[k].x-S.trail[n].x)+iabs(S.trail[k].y-S.trail[n].y);
        k=n; tx=S.trail[k].x; ty=S.trail[k].y; if(dist>=16)break; }
      if(dist<16&&far>40){ tx=a->x; ty=a->y; }
      { u16 key=steer(b,tx,ty,1);
        if(key&&far>24&&b->x==S.lastX&&b->y==S.lastY) S.stuck++; else if(S.stuck) S.stuck--;
        S.lastX=b->x; S.lastY=b->y;
        if((S.stuck>40||far>112)&&canWarp(l,p)) warpPartner(l,p);
        return key; }
    }
}

/* changes the DS makes to bosses in solo play */
static void bosses(void){
    Ent *e=(Ent *)A_ENTITIES; int i;
    for(i=0;i<128;i++,e++){
        if(!e->next)continue;
        /* plant boss: both parts of an open flower share one colour */
        if(e->kind==3&&e->id==0x2d&&e->type==0){
            Ent *q=BP(e,0x70);
if(q&&q->next) B8(q,0x1e)=B8(e,0x1e);
        }
        /* the ghost goes for the Link in use, not for the partner walking along */
        else if(e->kind==6&&e->id==0x3d&&e->type==0&&e->action==2&&S.together) e->type2=S.lead;
        /* somebody the second Link talks to: only while he is the one in use */
        else if(e->kind==6&&e->id==0x41&&e->_47==2){ if(!S.lead){ e->_47=0; LINKS[1].faceLock=0; } }
        /* Vaati's storm ring: each Link only sees his own coloured orb */
        else if(e->kind==4&&e->id==0x10&&e->type&&e->action==1){
            int own=e->type-1==S.lead;
            if(B8(e,0x23)!=own){ ((void(*)(Ent *,u32))F_SETANIM)(e,own); B8(e,0x1e)=(B8(e,0x1e)&15)|(own?e->type+6:6)<<4; }
        }
        /* Vaati's shots: a struck shot flies to the Link of its next colour, and the last one back to Vaati.
           The hit is already registered but not yet handled, so only its direction needs changing. */
        else if(e->kind==4&&e->id==0x11&&(B8(e,0x41)&0x80)&&e->touched){
            Ent *to=0;
            if(e->action==1){ if(e->type) to=e->parent; }
            else if(e->action==2){
                int c=(B8(e,0x1e)&0x0f)-7;
                if(c==e->touched->type){
                    if(e->subtimer+1<B8(e,0x75)){ if(!S.together&&(c==0||c==1)) to=LINKS[c^1].e; }
                    else to=e->parent;
                }
            }
            if(to) B8(e,0x3e)=((u32(*)(Ent *,Ent *))F_DIRTO)(e,to);
        }
    }
}

static void partnerColour(void);

/* Floors over a pit that only their owner can see. The game hides those of everybody but green when it sets up a
   floor of the stage; remember them, and show those of the Link in use. */
void recordFloor(u32 kind,u32 cell){ if(SOLO&&S.floors<MAXFLOORS) FLOORS[S.floors++]=(kind-0xf)<<12|cell; }
static void showFloors(void){
    int i,want=S.lead?S.colour+1:0; u32 src;
    if(!S.floors||S.floorLead==want||R8(A_PAUSE)) return;
    for(i=0;i<S.floors;i++){
        u32 cell=FLOORS[i]&0xfff, own=FLOORS[i]>>12, k=0xf+want;
        if(own!=S.lead){ u32 above=((u32(*)(u32,u32))F_ACTTILE)((cell-0x40)&0xffff,0x4000); k=(above==0x43||above==6)?0x13:0x14; }
        ((void(*)(u32,u32,u32))F_REWCELL)(k,cell,0x4000);
    }
    if(R8(A_GAME+1)!=1){
        src=R32(A_GFXBASE)+O_FLOORGFX+want*0x80;
        for(i=0;i<16;i++){ R32(0x06004C00+i*4)=R32(src+i*4); R32(0x06005000+i*4)=R32(src+0x40+i*4); }
    }
    S.floorLead=want;
}

/* The "YOU" tag of the game, shown over the Link you have just switched to (4 seconds, like on the DS). */
static void youTag(void){
    Ent *e=(Ent *)A_ENTITIES, *tag=0, *me=LINKS[S.lead].e; int i;
    for(i=0;i<128;i++,e++) if(e->next&&e->kind==6&&e->id==0x2e&&e->type==0){ tag=e; break; }
    if(S.tagLead!=S.lead){
        S.sit=0; S.tagLead=S.lead; R8(A_GAME+0x6d)|=2;
        if(tag) { if(tag->timer) tag->timer=0xff; }
        else tag=((Ent *(*)(u32,u32,u32))F_NEWSET)(0x2e,0,0xff);
    }
    if(tag&&tag->action){ tag->touched=me; B8(tag,0x1e)=(B8(tag,0x1e)&0xf0)|(7+S.lead); }
}
static void solo(void){
    u16 phys=HELD[0], msg=phys&KIDLE, k, out[2], extra=0, tap=0; int i;
    Link *l,*p; Ent *e0=LINKS[0].e,*e1=LINKS[1].e;
    u32 st=R8(A_MAINSTATE);
    if(!((st==2&&R8(A_SUBSTATE)==9)||(st==10&&R8(A_SUBSTATE)==4))||!e0||!e1){ if(S.ready){ S.floors=0; S.floorLead=0; } S.ready=0; return; }
    if(!S.ready){ S.ready=1; S.lead=S.tagLead=0; S.together=1; S.hp[0]=e0->health; S.hp[1]=e1->health; S.nut=LINKS[0]._3e&0x3f; S.lTime=200; S.selTime=200; S.swing=S.lastHold=0; trailReset(); }
    phys&=0x3ff;
    k=phys&~S.phys; S.phys=phys;
    /* pause screen: L and R choose the partner's colour */
    { u16 raw=~R16(0x04000130)&(KL|KR), n=raw&~S.raw; S.raw=raw;     /* the game hides the buttons while paused */
      if(R8(A_PAUSE)&&(n==KL||n==KR)){ S.colour=(S.colour+(n==KR?1:2))%3; sound(0x1F5); } }
    l=&LINKS[S.lead]; p=&LINKS[S.lead^1];

    if(!msg&&!R8(A_PAUSE)){
        /* L: act on press, whistle when held */
        if(k&KL){
            S.lTime=0; S.from=S.lead;   /* who you were before this press */
            if(l->e->action==2||p->e->action==2) ;                       /* one carries the other: not now */
            else if(S.together){ S.together=0; sound(0xC5); }
            else if(canAct(l)&&p->e->health){ S.lead^=1; sound(0xC5); }
            l=&LINKS[S.lead]; p=&LINKS[S.lead^1];
        }
        if(phys&KL){
            if(S.lTime<200)S.lTime++;
            if(S.lTime==18){
                Link *to=&LINKS[S.from], *o=&LINKS[S.from^1];
                /* the other Link comes to the one you were using, and green leads again */
                if(canWarp(to,o)){ warpPartner(to,o); S.lead=0; S.together=1; sound(0x1F5); l=&LINKS[0]; p=&LINKS[1]; trailReset(); }
                else S.lTime=17;
            }
        }
        /* Select: tap = radar, hold = map */
        if(phys&KSEL){ if(S.selTime<200)S.selTime++; if(k&KSEL)S.selTime=0; if(S.selTime>=10)extra|=KL; }
        else { if(S.selTime<10)tap=KSEL; S.selTime=200; }
        if(!p->e->health&&S.together)S.together=0;
    }
    { u16 move=phys&~(KL|KSEL);
      out[S.lead]=move|msg;
      if(msg||R8(A_PAUSE)) out[S.lead^1]=msg?phys|msg:0;      /* the menu does not close for a player marked idle */
      else if(!S.together){
        /* The one who waits is only marked idle for the enemies, in beforeObjects(): a player marked here cannot be
           touched at all. He is not hurt, but the Link in use can run into him, lift him and throw him. */
        out[S.lead^1]=0;
        if(!(l->bind&0x80)&&p->e->action!=2&&!(p->e->iframes&&p->e->iframes<0x80)){
            int near=iabs(l->e->x-p->e->x)<28&&iabs(l->e->y-p->e->y)<28&&!l->attack;
            p->e->iframes=near?0:0xfe;
        }
      }
      else {
        S.grip=0;
        out[S.lead^1]=follow(l,p,move);
        p->e->iframes=S.grip?0:0xfe;   /* not hurt; but the game forbids grabbing with this timer on */
        if(!p->floorIgnore&&l->e->action!=3&&l->e->action!=0x11&&l->e->action!=0x12) p->floorIgnore=1;
      }
    }
    /* player one always opens the pause menu, player two would get one without choices */
    if(S.lead&&!msg&&!R8(A_PAUSE)&&(phys&KSTART)){ out[1]&=~KSTART; if(k&KSTART){ out[0]=KSTART; if(e0->iframes&0x80) e0->iframes=0; } }
    for(i=0;i<2;i++){ HELD[i]=out[i]; NEW[i]=out[i]&~S.prevOut[i]; S.prevOut[i]=out[i]; }
    HELD[0]|=extra; NEW[0]|=tap;

    bosses();
    youTag();
    /* the partner never costs health while walking along */
    if(S.together&&p->e->health<S.hp[S.lead^1]&&p->e->health){ p->e->health=S.hp[S.lead^1]; R8(A_GAME+0x60+(S.lead^1))=p->e->health; }
    /* shared health */
    for(i=0;i<2;i++){ Ent *a=i?e1:e0,*b=i?e0:e1; int o=i^1;
        if(a->health!=S.hp[i]){ if(a->health){ b->health=a->health; R8(A_GAME+0x60+o)=a->health; } break; } }
    S.hp[0]=e0->health; S.hp[1]=e1->health;
    /* shared power-ups */
    for(i=0;i<2;i++) if((LINKS[i]._3e&0x3f)!=S.nut){
        S.nut=LINKS[i]._3e&0x3f; LINKS[i^1]._3e=(LINKS[i^1]._3e&0xc0)|S.nut; break; }
    /* keys: walking together, the Link in use has them all */
    if(S.together&&R8(A_GAME+0x5c+(S.lead^1))){ R8(A_GAME+0x5c+S.lead)+=R8(A_GAME+0x5c+(S.lead^1)); R8(A_GAME+0x5c+(S.lead^1))=0; }
    showFloors();
    /* one purse, so green always takes the medal */
    if(R32(A_GAME+0x10)){ R32(A_GAME+0x0C)+=R32(A_GAME+0x10); R32(A_GAME+0x10)=0; }
    /* camera */
    { Ent *t=(Ent *)R32(A_CAMERA); if(t==e0||t==e1)R32(A_CAMERA)=(u32)LINKS[S.lead].e; }
}

/* replaces the game's function: turn key history into held/new keys, then run the solo logic */
void unpackKeys(void){
    int i; R8(A_LOCAL)=0; s32 f=*(volatile s32 *)A_FRAME;
    for(i=0;i<4;i++){
        u16 k=R16(A_RING+i*32+((f-2)&15)*2)&0x7ff;
        NEW[i]=f>7?k&~HELD[i]:0; HELD[i]=k;
    }
    solo();
    partnerColour();
}

/* replaces the link cable driver: a second console that is always there */
u32 linkUpdate(u32 *rx){
    u8 *s=(u8 *)A_LINK; u32 *tx=*(u32 **)(s+0x1c); int i;
    s[0]=8; s[1]=2; s[2]=3; s[3]=3; s[4]=1; s[5]=1; s[6]=1; s[8]=8; s[0xb]++;
    for(i=0;i<5;i++) rx[i]=rx[i+5]=tx[i+1];
    if(*(u8 *)rx==0x50) for(i=1;i<6;i++) ((u16 *)(rx+5))[i]=0;
    return 0x8383;
}
int soloTogether(void){ return SOLO&&S.ready&&S.together; }

#define RINGVRAM 0x06017000                 /* 4 sprite tiles the game leaves empty */
/* The ring around the item in use, in the colour of that Link. Made from the corner of the grey frame, mirrored
   four times. Returns 0 if the tiles turn out to be used for something else. */
static int ring(volatile u16 *m){
    static const u8 TONE[16]={0,15,15,15,15,15,15,15,15,15,3,4,5,7,14,15};
    volatile u32 *d=(volatile u32 *)RINGVRAM; u32 sum=0, any=0, v; int i,x,y;
    for(i=0;i<32;i++){ v=d[i]; any|=v; sum=(sum<<1|sum>>31)+v; }
    if(any) return S.ringOk&&sum==S.ringSum;
    sum=0;
    for(i=0;i<4;i++) for(y=0;y<8;y++){
        u32 row=0;
        for(x=0;x<8;x++){
            int px=x+(i&1)*8, py=y+(i>>1)*8, tx, ty; u32 c=0; u16 cell;
            if(px<12&&py<12&&!(px>=5&&py>=5&&px+py>=12)){
                cell=m[(1+(py>>3))*32+26+(px>>3)]; tx=cell&0x400?7-(px&7):px&7; ty=cell&0x800?7-(py&7):py&7;
                c=R32(0x0600C000+(cell&0x3ff)*32+ty*4)>>(tx*4)&15; c=TONE[c];
            }
            row|=c<<(x*4);
        }
        d[i*8+y]=row; sum=(sum<<1|sum>>31)+row;
    }
    S.ringSum=sum; S.ringOk=1;
    return 1;
}

/* the game's loader for the one item icon: both icons are drawn below, so only ask for a redraw */
void iconGfx(void){ S.icon[0]=S.icon[1]=0xff; }

/* Before the objects move. The game shows some things only on the screen of one player, and plays some messages only
   there: for as long as the objects run, that is the Link in use. Enemies leave a partner who walks along alone. */
void beforeObjects(void){
    if(!SOLO) return;
    static const u8 AIM[][2]={{3,0x64},{5,0x64},{7,0x64},{0x12,0x58},{0x26,0x64},{0x28,0x64}};
    Ent *e=(Ent *)A_ENTITIES,*me,*other; int i,j,n=0,o=S.lead^1;
    if(!S.ready) return;
    me=LINKS[S.lead].e; other=LINKS[o].e;
    R8(A_LOCAL)=S.lead;
    if(!(S.together&&S.grip)&&!(LINKS[S.lead].bind&0x80)) HELD[o]|=KIDLE;   /* unless he is lending a hand */
    for(i=0;i<128;i++,e++){
        if(!e->next) continue;
        if(e->kind==3){
            for(j=0;j<6;j++) if(e->id==AIM[j][0]&&BP(e,AIM[j][1])==other&&iabs(e->x-other->x)+iabs(e->y-other->y)>24) BP(e,AIM[j][1])=me;
        } else if(e->kind==6){
            if(e->id==0x25&&n<8) S.brk[n++]=e->health;
            /* the marker at the edge of the screen: points to the Link not in use */
            else if(e->id==0x10&&e->type==1&&e->action&&e->type2!=o){
                e->type2=o; BP(e,0x58)=other; B8(e,0x1e)=(7+o)*0x11; ((void(*)(Ent *,u32))F_SETANIM)(e,o);
            }
        }
    }
}
/* after the objects have moved, before they are drawn */
void afterObjects(void){
    if(!SOLO) return;
    Ent *e=(Ent *)A_ENTITIES; int i,n=0;
    R8(A_LOCAL)=0;
    if(!S.ready) return;
    for(i=0;i<128;i++,e++){
        if(!e->next||e->kind!=6) continue;
        if(e->id==0x3d&&e->type==0&&e->action==3) B8(e,0x1c)=(B8(e,0x1c)&~3)|1;       /* ghost */
        else if(e->id==0x25&&n<8){                 /* two Links striking in step do double damage */
            int d=S.brk[n++]-e->health;
            if(S.together&&d>0&&e->health&&B8(LINKS[0].e,0x21)==B8(LINKS[1].e,0x21)) e->health=e->health>d?e->health-d:1;
        }
    }
}

/* HUD like the DS in single play: green's item left, red's right, the one not in use faded */
void iconObj(u32 page){
    volatile u16 *o=(volatile u16 *)(A_OAM+((page&1)<<10)), *t=(volatile u16 *)A_HUDOBJ;
    int i,n,r,c;
    for(i=0;i<2;i++){
        u8 *l=(u8 *)&LINKS[i]; u32 item=l[0x1c], fade=S.ready&&S.lead!=i, pal;
        if(!item||item>16){ o[i*4]=0xA0; o[i*4+1]=0; o[i*4+2]=0xA0; continue; }
        pal=R8(A_ITEMPAL+(item==7&&(l[0x0f]&2)?4:item));
        o[i*4]=(t[0]&0xff00)|((10+*(s8 *)(A_ITEMPOS+item*2+1))&0xff);
        o[i*4+1]=(t[1]&0xfe00)|((188+i*24+*(s8 *)(A_ITEMPOS+item*2))&0x1ff);
        o[i*4+2]=(t[2]&0x0c00)|(0x2e8+i*4)|pal<<12;
        if(S.icon[i]!=(item|fade<<7)){
            volatile u32 *d=(volatile u32 *)(0x06015D00+i*0x80), *s=(volatile u32 *)(R32(A_GFXBASE)+R32(R32(A_ITEMGFX+item*4)));
            S.icon[i]=item|fade<<7;
            for(n=0;n<32;n++) d[n]=s[n]&(fade?(n&1?0x0f0f0f0f:0xf0f0f0f0):~0u);
        }
    }
    /* coloured ring */
    { volatile u16 *m=(volatile u16 *)A_HUDMAP; int on;
      if(m[32+26]!=0x143c) m+=0x400;
      on=S.ready&&m[32+26]==0x143c&&ring(m);
      for(i=0;i<4;i++){
        volatile u16 *q=o+8+i*4;
        if(!on){ q[0]=0xA0; q[1]=0; q[2]=0xA0; continue; }
        q[0]=(t[0]&0xff00)|(8+(i>>1)*8); q[1]=(t[1]&0xc000)|(184+S.lead*24+(i&1)*8)|(i&1?0x1000:0)|(i&2?0x2000:0);
        q[2]=(t[2]&0x0c00)|0x380|(7+S.lead)<<12;
      }
    }
    /* second frame: a copy of the first one, three cells to the left */
    for(i=0;i<2;i++){
        volatile u16 *m=(volatile u16 *)(A_HUDMAP+i*0x800);
        if(m[32+26]!=0x143c) continue;
        for(r=1;r<4;r++) for(c=23;c<26;c++) if(m[r*32+c]!=m[r*32+c+3]){ m[r*32+c]=m[r*32+c+3]; R8(A_COCKPIT+2)=1; }
    }
}

/* The Link that waits sits down, like on the DS. The GBA has no such animation of its own; 0xbb is the
   seated picture of another one, held still. */
enum { SIT=0xbb, SITDOWN=0x14 };
void idlePose(Ent *e,Link *l){
    if(!SOLO) return;
#ifdef POSETEST
    if(e->type==1&&R16(0x0203FD00)!=0xffff) l->motion=R16(0x0203FD00);
#else
    if(S.ready&&!S.together&&e->type==(S.lead^1)&&(l->motion==0||l->motion==SIT||l->motion==SITDOWN)&&!l->jump&&!l->hold&&e->action!=6&&e->health){
        if(S.sit<8) S.sit++;
        l->motion=S.sit<8?SITDOWN:SIT; e->facing=4;
    } else if(l->motion==SIT||l->motion==SITDOWN) l->motion=0;
#endif
}

/* n words: make d a copy of s[0] (c=1) or s[1] (c=2), or put back what was there (c=0). first/skip: words compared */
static int same(volatile u32 *a,volatile u32 *b,int from,int to){ for(;from<to;from++) if(a[from]!=b[from]) return 0; return 1; }
static int recolour(volatile u32 *d,volatile u32 *blue,volatile u32 *purple,u32 *red,int c){
    volatile u32 *s=c==2?purple:blue; int i, was=same(d,blue,1,8)||same(d,purple,1,8);
    if(!c){ if(!was||!red[1]) return 0; s=red; }
    else { if(same(d,s,1,8)) return 0; if(!was) for(i=0;i<8;i++) red[i]=d[i]; }
    for(i=0;i<8;i++) d[i]=s[i];
    return 1;
}

/* colour of the partner. Everything that is red because it belongs to the second player follows along. */
static void partnerColour(void){
    volatile u32 *p=(volatile u32 *)(A_PALBUF+24*32); u8 *m; int i;
    /* the four Link palettes are in place: their second halves are the same */
    if(same(p,p+8,4,8)&&same(p,p+16,4,8)&&p[5]&&recolour(p,p+8,p+16,S.redPal,S.colour)) R32(A_PALDIRTY)|=1u<<24;
    if(!S.ready) return;
    /* Floor pads that only one Link can use: draw the second player's pads with the tiles of the chosen colour.
       The pads themselves stay his. (The tiles are animated, so the map is changed and not the tiles.) */
    if(S.redraw&&!R8(A_PAUSE)){ S.redraw--; R8(A_MAPDIRTY)=R8(A_MAPDIRTY+1)=1; }
    m=((u8 *(*)(u32))F_BGBUF)(0x4000);
    { u16 *ix=(u16 *)(m+0x6004)+0x177, *d=(u16 *)(m+0x7004)+ix[0]*4, *b=(u16 *)(m+0x7004)+ix[1]*4, *sc=(u16 *)(m+4), *o;
      u16 base=b[0]-1;                              /* red, blue and purple are neighbours */
      if(ix[0]>=0x800||ix[1]!=ix[0]+1||((u16 *)(m+0x7004))[(ix[0]-1)*4]!=(u16)(base-1)||d[0]==(u16)(base+S.colour)) return;
      for(i=0;i<4;i++) d[i]=b[i]-1+S.colour;
      for(i=0;i<0x1000;i++) if(sc[i]==ix[0]){
        o=(u16 *)A_MAPBUF+((i&0x3f)<<1)+((i&0xfc0)<<2);
        o[0]=d[0]; o[1]=d[1]; o[0x80]=d[2]; o[0x81]=d[3];
      }
      S.redraw=4; }
}

/* ---- "Choose a game" ----
   The screen has two cards. Four Swords now has two positions, told apart by a label painted on its card:
   A Link to the Past, Four Swords SOLO, Four Swords LINK CABLE. */
#define PICK (R32(A_PICK)==SOLOMAGIC)
static const u8 FONT[][8]={                              /* 7 pixels wide, leftmost pixel = 0x40 */
    {0x3E,0x63,0x60,0x3E,0x03,0x03,0x63,0x3E},   /* S */
    {0x3E,0x63,0x63,0x63,0x63,0x63,0x63,0x3E},   /* O */
    {0x60,0x60,0x60,0x60,0x60,0x60,0x60,0x7F},   /* L */
    {0x3F,0x0C,0x0C,0x0C,0x0C,0x0C,0x0C,0x3F},   /* I */
    {0x63,0x73,0x7B,0x7F,0x6F,0x67,0x63,0x63},   /* N */
    {0x63,0x66,0x6C,0x78,0x78,0x6C,0x66,0x63},   /* K */
    {0x3E,0x63,0x60,0x60,0x60,0x60,0x63,0x3E},   /* C */
    {0x1C,0x36,0x63,0x63,0x7F,0x63,0x63,0x63},   /* A */
    {0x7E,0x63,0x63,0x7E,0x63,0x63,0x63,0x7E},   /* B */
    {0x7F,0x60,0x60,0x7E,0x60,0x60,0x60,0x7F},   /* E */
    {0,0,0,0,0,0,0,0}};
static const u8 TEXT[2][11]={{2,3,4,5,10,6,7,8,2,9,255},{0,1,2,1,255}};
/* colour of one pixel of the label in the palette of the card, 0 = the card shows */
static int labelPixel(const u8 *s,int x,int y){
    int n=0,w,x0,i,c; while(s[n]!=255) n++;
    w=n*8+11; x0=(96-w)/2; x-=x0; y-=2;
    if(x<0||x>=w||y<0||y>13) return 0;
    if((x==0||x==w-1)&&(y==0||y==13)) return 0;
    if(x==0||x==w-1||y==0||y==13) return 14;
    x-=6; y-=3; if(x<0||y<0||y>7) return 1;
    i=x>>3; c=x&7; if(i>=n||c==7) return 1;
    return FONT[s[i]][y]&(0x40>>c)?(y<4?15:13):1;
}
enum { LTILE=0x1C0, LCOL=5, LROW=12 };                   /* free tiles; 12x2 cells at the bottom of the card */
static void menuLabel(int force){
    volatile u16 *map=(volatile u16 *)0x0600D800; const u8 *s=TEXT[PICK]; int cx,cy,x,y;
    if(!force&&map[LROW*32+LCOL]==(0x9000|LTILE)) return;
    for(cy=0;cy<2;cy++) for(cx=0;cx<12;cx++){
        int cell=(LROW+cy)*32+LCOL+cx, t=LTILE+cy*12+cx;
        for(y=0;y<8;y++){
            u32 v=R32(0x06000000+(cell+1)*32+y*4);       /* the picture of the card uses its tiles in order */
            for(x=0;x<8;x++){ u32 c=labelPixel(s,cx*8+x,cy*8+y); if(c) v=(v&~(15u<<x*4))|c<<x*4; }
            R32(0x06000000+t*32+y*4)=v;
        }
        map[cell]=0x9000|t;
    }
}
static void pick(int solo){ R32(A_PICK)=solo?SOLOMAGIC:0; menuLabel(1); }
/* Solo mode starts when it is chosen, not before: on this screen the link port works as in the original game. */
void menuInit(void){
    if(SOLO){ R32(A_MODE)=0; ((void(*)(void))F_LINKINIT)(); }
    ((void(*)(void))F_MENUINIT)();
}
void menuSlide(void){
    if(!PICK||R16(0x0600D800+(LROW*32+LCOL)*2)!=(0x9000|LTILE)) pick(1);
    ((void(*)(void))F_MENUSLIDE)();
}
void menuKeys(void){
    u16 k=R16(A_NEWKEYS); int next=k&(KRIGHT|KDOWN), card=R8(A_MENUCARD);
    if(k&KDIR){
        if(!card) pick(next!=0);                         /* from A Link to the Past to the first or the last */
        else if(next?PICK:!PICK){ pick(!next); sound(66); return; }
    } else if(k&(KA|KSTART)&&card&&PICK){ ((void(*)(void))F_LINKSTOP)(); R32(A_MODE)=SOLOMAGIC; }
    ((void(*)(void))F_MENUKEYS)();
}
