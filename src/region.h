/* Addresses per region. Everything else in the code is shared. */
#if defined(EU)
#define A_LINK      0x020307A0  /* link cable state */
#define A_PLAYERS   0x03006B30  /* 4 Link slots, 0x90 bytes each */
#define A_GAME      0x03006D80  /* game state */
#define A_MAINSTATE 0x03006E10
#define F_LINKUPD   0x0800C82C
#define A_MENUTABLE 0x084A3580  /* what the "Choose a game" screen does in each of its states */
#define F_MENUINIT  0x08030F71  /* 0: set the screen up */
#define F_LINKINIT  0x0800C6FD  /* link port: start afresh */
#define F_LINKSTOP  0x0800C7DD  /* link port: off */
#define F_MENUSLIDE 0x080310B9  /* 1: the cards slide in */
#define F_MENUKEYS  0x08031305  /* 4: wait for a key */
#define F_UNPACK    0x08037F94
#define F_CLASH     0x0803C05C
#define F_SOUND     0x0800D52D
#define F_DIRTO     0x0803D80D  /* direction from one object to another, 0-31 */
#define A_HUDOBJ    0x02030A80  /* sprite template of the item icon */
#define A_HUDMAP    0x0202D110  /* two HUD tile maps */
#define A_ITEMGFX   0x084A33A8
#define A_ITEMPAL   0x0813EA1C
#define A_ITEMPOS   0x0813EA2D
#define F_ICONGFX   0x0802DE18
#define F_ICONOBJ   0x0802DE50
#define F_ANIM      0x080012A0
#define F_NEWSET    0x0804D369  /* create a set object: id, type, type2 */
#define F_FLOOR     0x080132C8  /* coloured floors at floor set-up */
#define F_FLOORSKIP 0x0801332A
#define F_ENCOUNTER 0x0802BCF8  /* first thing after the pause check, before the objects */
#define F_AFTER     0x08014DC0  /* first thing after the objects */
#define F_ACTTILE   0x0800965D  /* what a map cell does */
#define F_REWCELL   0x080149B5  /* change one map cell */
#define O_FLOORGFX  0x448A0     /* tiles of the coloured floors, 0x80 bytes per player */
#define F_SETANIM   0x08003991  /* start an animation of an object */
#define F_BGBUF     0x080162D1  /* map layer data */
#define F_MOTION    0x08001484  /* picks the pose of a Link */
#elif defined(USA)
#define A_LINK      0x02030790
#define A_PLAYERS   0x03006A30
#define A_GAME      0x03006C80
#define A_MAINSTATE 0x03006D10
#define F_LINKUPD   0x0800C54C
#define A_MENUTABLE 0x08427948
#define F_MENUINIT  0x080308F9
#define F_LINKINIT  0x0800C41D
#define F_LINKSTOP  0x0800C4FD
#define F_MENUSLIDE 0x08030A41
#define F_MENUKEYS  0x08030C8D
#define F_UNPACK    0x08037750
#define F_CLASH     0x0803B73C
#define F_SOUND     0x0800D24D
#define F_DIRTO     0x0803CECD
#define A_HUDOBJ    0x02030A70
#define A_HUDMAP    0x0202D110
#define A_ITEMGFX   0x08427768
#define A_ITEMPAL   0x0813D72C
#define A_ITEMPOS   0x0813D73D
#define F_ICONGFX   0x0802D820
#define F_ICONOBJ   0x0802D858
#define F_NEWSET    0x0804C939
#define F_FLOOR     USA_FLOOR
#define F_FLOORSKIP (USA_FLOOR+0x62)
#define F_ENCOUNTER 0x0802B74C
#define F_AFTER     0x08014900
#define F_ACTTILE   0x08009381
#define F_REWCELL   0x080144F1
#define O_FLOORGFX  0x44920
#define F_SETANIM   0x08003871
#define F_BGBUF     0x08015DC1
#define F_ANIM      USA_ANIM
#define F_MOTION    USA_MOTION
#endif
/* same in both regions */
#define A_PALBUF    0x020163D0  /* palettes before upload */
#define A_PALDIRTY  0x0200B310
#define A_MAPORG    0x03000468
#define A_MAPBUF    0x02016D90
#define A_MAPDIRTY  0x02000028
#define A_MODE      0x0203FFF8  /* SOLOMAGIC while solo mode runs; unused RAM */
#define A_PICK      0x0203FFFC  /* the same, for the label shown in the menu */
#define SOLOMAGIC   0x4F4C4F53
#define A_MENUCARD  0x02016D62  /* card in front: 0 A Link to the Past, 1 Four Swords */
#define A_NEWKEYS   0x03000BD0
#define A_LOCAL     0x03000414  /* the player whose screen this is */
#define A_COCKPIT   0x03000420
#define A_OAM       0x03005E20
#define A_GFXBASE   0x03000030
#define A_RING      0x0200B1D0  /* key history, 16 frames per player */
#define A_FRAME     0x03000494
#define A_HELD      0x03000940
#define A_NEW       0x03005E10
#define A_MESSAGE   0x02000010
#define A_CAMERA    0x03000450
#define A_SUBSTATE  0x03005050
#define A_PAUSE     0x03000E31
#define A_ENTITIES  0x03001050  /* 128 objects, 0x80 bytes each */
#define A_STATE     0x0203FC00  /* unused RAM, cleared at boot */
