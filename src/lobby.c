/* lobby.c -- the network lobby (0x589f10 .. 0x58bbd0): the "menu\netlobby" screen lobby_Screen, its
   form parts (lobby_Add* / lobby_Show*), the player / city and profession pickers (Menu\CHOOSEPLAYER,
   Menu\CHOOSEPROFESSION) and this player's lobby record lobby_Player (CMLOBBYPLAYER, cm_types.h) with the
   "Network" profile of ai_OptionsFileArray; the lobby messages go through cm.c's cm_Lobby* API.
   Name unknown (@named_by -). Start: the previous unit ends with "gamedata/screenshots/gilde%04i.bmp" 0x62aa58,
   then the globals 0x62aa7c .. 0x62aa88 open this unit's .data block, whose first literal "menu\netlobby" is
   used by 0x589f10 (code seam at the nop fill 0x589f08). End: the literals climb through 0x58ba70; the next block
   starts with "Handel\Handel_PRODUKTION" 0x62b038 (0x58bd60), so its table init 0x58bbd0 opens the next unit.
   Its texts are slots of txt_Ptrs named in txt_views.h (the button labels TXT_LOBBY_BUTTONS / (TXT_LOBBY_BUTTONS + 1) /
   (TXT_LOBBY_BUTTONS + 2), the info-window slots TXT_TITEL_WEIBLICH + 1, TXT_LOBBY_PLAYER_INFO + 2, TXT_LOBBY_PLAYER_INFO + 3, TXT_LOBBY_READY,
   TXT_LOBBY_MSG_PRIVATE, TXT_BERUFE_WEIBLICH, TXT_BERUFE_KLASSENNAME).
   unit of rea 8cef7d5b (src/game/unk_589f10.c); boundaries in decl/text.dcl */
#include "d2_types.h"
#include "txt_views.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "d3.h"
#include "d2.h"
#include "cm.h" /* the lobby API, UDPSERVER cm_NetGame, CMLOBBYPLAYER */
#include "sv.h"
#include "f3gm.h"
#include "io_text.h"
#include "lobby.h"
#include "di_input.h"
#include "data_views.h"
#define GAPDATA __declspec(align(1)) unsigned char

void lobby_Nothing(
    void); /* unlinked, defined at the end of the unit (an empty body above its callers would let VC6 drop the calls) */

/* full rebuild: the symbols whose original addresses the code above spells literally */
extern char ai_OptionsFileArray[288];
extern GAPDATA full_data_602568[];
extern GAPDATA full_data_6230f8[];
extern GAPDATA full_data_623108[];
extern GAPDATA full_data_623110[];
extern GAPDATA full_data_623594[];
extern GAPDATA full_data_6240cc[];
extern GAPDATA full_data_6240e0[];
extern GAPDATA full_data_6250d0[];
extern GAPDATA full_data_6250e4[];
extern GAPDATA full_data_6250ec[];
extern GAPDATA full_data_6250f8[];
extern GAPDATA full_data_625100[];
extern GAPDATA full_data_62510c[];
extern GAPDATA full_data_60ea78[];
extern GAPDATA full_data_629188[];
#include "f3init_types.h"
#include "f3init.h"
#include "net.h"
#include "gfx.h"
#include "d3_io_a.h"
#include "main.h"
#include "mission.h"
#include "menu.h"
#include "ch.h"
extern int main_ChoosePlayer(int mask, int flag);

int sprintf(char *buf, const char *fmt, ...);

int lobby_Buttons[2] = {
    -1}; /* 0x62aa7c, the controls of the lobby form's button row 4 (sv_ButtonRow): [0] ready, [1] the character (the player and profession pickers) */
int lobby_LeaveButton =
    -1; /* 0x62aa84, the control of the button row 8: leave the lobby */
int lobby_Form =
    -1; /* 0x62aa88, the lobby form "menu\netlobby" (d2_OpenForm), -1: not open */
unsigned int *lobby_List =
    0; /* 0x6f267c, cm's player list (cm_LobbyPlayerList): the count, then the eight player ids */
int lobby_ChatShown =
    0; /* 0x6f2680, the chat line count the chat box last showed (lobby_ShowChat grows the box and takes the frame's count when lobby_ChatNewest exceeds it) */
int lobby_ChatNewest =
    0; /* 0x6f2684, the chat lines of the frame: lobby_ShowChat counts the records as it prints them, then copies it into lobby_ChatShown */
int lobby_ToChat; /* 0x6f5e00, the id of the player the chat lines go to (the selected list line), -1: everybody */
CMLOBBYPLAYER
lobby_Player; /* 0x6f5e20, this player's record as sent to the lobby (join / change) */
CMLOBBYPLAYER *
    lobby_Me; /* 0x6f5e78, this player's record in cm's table (cm_LobbyMyPlayer) */
int lobby_Rows
    [8]; /* 0x6f5e80, the text control of each line of the player list */
int lobby_MyRow; /* 0x6f5ea0, the player list line of this player */
int *
    lobby_StatePtr; /* 0x6f5ea4, cm's lobby state (cm_LobbyState): [1] a lobby message came in */

/* 0x589f10, the network lobby screen: clears this player's record lobby_Player, fills it from the "Network"
   profile (or from the joined saved game's character), joins the lobby (cm_LobbyJoin) and fetches the player
   list; without a lobby state or an own record it shows the message box text 0x87 until a right click or
   escape. Then it opens "menu\netlobby" with its chat input, buttons, city, own player and player list and runs
   the frame loop: enter toggles the chat input and sends the typed line to lobby_ToChat (0: everybody), the
   ready button toggles ready, the character button (when not ready) runs the player and profession pickers and
   sends the changed record, a click on a player line selects it as the chat target, the leave button leaves
   (returns -1, as does a lost connection); all players ready pops the screen. On leaving it writes the own
   record back to init_PlayerProfileData and the "Network" profile. */
int lobby_Screen(void) {
  char buf[256];
  char text[256];
  char name[72];
  int ret;
  int state;
  int win;
  int input;
  int slot;
  int sel;
  unsigned int i;

  ret = 0;
  cm_LobbyClearChat();
  AI_ZERO_AT(offset lobby_Player, 0x57);
  lobby_List = 0;
  lobby_ToChat = -1;
  lobby_StatePtr = cm_LobbyState();
  if (lobby_StatePtr == 0) {
    win = d2_OpenForm(0, 0, "misc\\Messagebox_NONE_PERGA");
    d2_CentreViewWindows(win);
    io_PrintText(TXT_NET_ERROR);
    d2_ClickId = -1;
    while (dm_L.rup == 0 && dii_Last != DIK_ESCAPE) {
      if (sv_RunFrame(lobby_Screen, 0x24087) != 0)
        continue;
      d2_CloseView(win);
      return 0;
    }
    sv_PopRequest = 1;
    d2_CloseView(win);
    return 0;
  }
  GetPrivateProfileStringA("Network", "Name", "Vorname", lobby_Player.firstName,
                           0x20, ai_OptionsFileArray);
  GetPrivateProfileStringA("Network", "Familienname", "Nachname",
                           lobby_Player.familyName, 0x20, ai_OptionsFileArray);
  lobby_Player.coat =
      GetPrivateProfileIntA("Network", "Wappen", 0, ai_OptionsFileArray);
  lobby_Player.sex = (unsigned char)GetPrivateProfileIntA(
      "Network", "Geschlecht", 0, ai_OptionsFileArray);
  lobby_Player.faith = (unsigned char)GetPrivateProfileIntA(
      "Network", "Glauben", 0, ai_OptionsFileArray);
  lobby_Player.job = (unsigned char)GetPrivateProfileIntA("Network", "Beruf", 0,
                                                          ai_OptionsFileArray);
  slot = gm_TitleGroup(lobby_Player.job);
  lobby_Player.job = gm_TitleNumber(slot, 1);
  init_PlayerProfileData.status = 0x10;
  lobby_Player.status = 0x10;
  lobby_Player.reserved = -1;
  lobby_Player.talents[0] = 0x5a;
  lobby_Player.talents[1] = 0x46;
  lobby_Player.talents[2] = 0x78;
  lobby_Player.talents[3] = 0x46;
  lobby_Player.talents[4] = 0x5a;
  if (cm_GameNet.flags == 0x7f) {
    lobby_Player.job = (unsigned char)cm_JoinChar.char164;
    lobby_Player.sex = (unsigned char)cm_JoinChar.char09;
    lobby_Player.faith = (unsigned char)cm_JoinChar.char0c;
    lobby_Player.coat = cm_JoinChar.char54 - 0x59a;
    strcpy(lobby_Player.firstName, cm_JoinChar.text1);
    strcpy(lobby_Player.familyName, cm_JoinChar.text2);
  }
  slot = cm_LobbyJoin(&lobby_Player);
  if (slot == -1)
    return -1;
  while (cm_GetSlotState(slot) == 0)
    sv_PumpNet();
  if (cm_GetSlotState(slot) == 2) {
    txt_Format(buf, TXT_NET_SERVER_NO_ACCEPT);
    sv_MessageBox((intptr_t)buf, 0x100);
    return -1;
  }
  slot = cm_LobbyRequestList();
  if (slot == -1)
    return -1;
  while (cm_GetSlotState(slot) == 0)
    sv_PumpNet();
  d2_ShowPicture(0x7d6);
  lobby_Me = cm_LobbyMyPlayer();
  if (lobby_Me == 0) {
    win = d2_OpenForm(0, 0, "misc\\Messagebox_NONE_PERGA");
    d2_CentreViewWindows(win);
    io_PrintText(TXT_NET_ERROR);
    d2_ClickId = -1;
    while (dm_L.rup == 0 && dii_Last != DIK_ESCAPE) {
      if (sv_RunFrame(lobby_Screen, 0x24087) != 0)
        continue;
      d2_CloseView(win);
      return 0;
    }
    sv_PopRequest = 1;
    d2_CloseView(win);
    return 0;
  }
  lobby_Form = d2_OpenForm(0x3c, 0, "menu\\netlobby");
  d2_CentreViewWindows(lobby_Form);
  lobby_AddChatScroll();
  lobby_AddButtons();
  lobby_ShowCity();
  lobby_FetchPlayers();
  lobby_ShowMyPlayer();
  lobby_ShowPlayers();
  d2_SetForm(lobby_Form, 1);
  input = d2_GetWinObj(lobby_Form, 0, 0);
  d2_SetObjMax(input, 0x40);
  state = 0;
  d2_SetObjValue(input, "");
  d2_Objs_ptr[input].w = 0x26c;
  d2_Inputs_arr[d2_Objs_ptr[input].input].flags |= 0x200;
  d2_Inputs_arr[d2_Objs_ptr[input].input].w = 0x26c;
  d2_Inputs_arr[d2_Objs_ptr[input].input].maxw = 0x26c;
  d2_ClickId = -1;
  do {
    if (state == 0) {
      if (d2_FocusedInput != 0)
        state = 1;
      else if (dii_Last == DIK_RETURN) {
        d2_FocusInput(input);
        state = 1;
      }
    } else if (d2_FocusedInput == 0 || dii_Last == DIK_RETURN) {
      state = 0;
      strcpy(name, (char *)d2_GetObjValue(input));
      d2_SetObjValue(input, "");
      if (strlen(name) != 0) {
        if (lobby_ToChat != -1)
          cm_LobbySendChat(lobby_ToChat, name);
        else
          cm_LobbySendChat(0, name);
      }
    }
    if (net_Conn_rec.s == -1) {
      ret = -1;
      sv_PopRequest = 1;
    } else if (cm_LobbyAllReady() != 0) {
      sv_PopRequest = 1;
    } else if (d2_ClickId != -1) {
      if (d2_PointerObj == lobby_LeaveButton) {
        slot = cm_LobbyLeave();
        while (cm_GetSlotState(slot) == 0)
          sv_PumpNet();
        sv_PopRequest = 1;
        ret = -1;
      } else if (d2_PointerObj == lobby_Buttons[0]) {
        slot = cm_LobbySetReady(lobby_Me->ready == 0);
        while (cm_GetSlotState(slot) == 0)
          sv_PumpNet();
        d2_Objs_ptr[lobby_Buttons[0]].checked = lobby_Me->ready;
        if (cm_LobbyAllReady() != 0)
          sv_PopRequest = 1;
      } else if (d2_PointerObj == lobby_Buttons[1]) {
        if (lobby_Me->ready != 0) {
          slot = cm_LobbySetReady(0);
          while (cm_GetSlotState(slot) == 0)
            sv_PumpNet();
          d2_Objs_ptr[lobby_Buttons[0]].checked = lobby_Me->ready;
        }
        if (lobby_Me->ready == 0 && lobby_ChoosePlayer(0x24087, 1) != 0) {
          strcpy(lobby_Player.firstName, init_PlayerProfileData.firstName);
          strcpy(lobby_Player.familyName, init_PlayerProfileData.familyName);
          lobby_Player.coat = init_PlayerProfileData.coat - 0x59a;
          lobby_Player.sex = init_PlayerProfileData.sex;
          lobby_Player.faith = init_PlayerProfileData.faith;
          slot = cm_LobbyUpdatePlayer(&lobby_Player);
          while (cm_GetSlotState(slot) == 0)
            sv_PumpNet();
          if (lobby_ChooseProfession(0x24087) != 0) {
            lobby_Player.job = init_PlayerProfileData.job;
            slot = cm_LobbyUpdatePlayer(&lobby_Player);
            while (cm_GetSlotState(slot) == 0)
              sv_PumpNet();
          }
        }
      } else {
        /* a player line (not the own one): toggles it and makes it the chat target, the others off */
        sel = -1;
        for (i = 0; i < lobby_List[0]; i++) {
          if (i != lobby_MyRow && d2_PointerObj == lobby_Rows[i]) {
            d2_Objs_ptr[lobby_Rows[i]].checked =
                d2_Objs_ptr[lobby_Rows[i]].checked == 0;
            sel = i;
            if (d2_Objs_ptr[lobby_Rows[i]].checked != 0)
              lobby_ToChat = lobby_List[i + 1];
            else
              lobby_ToChat = -1;
            break;
          }
        }
        if (sel >= 0) {
          for (i = 0; i < lobby_List[0]; i++)
            if (sel != i)
              d2_Objs_ptr[lobby_Rows[i]].checked = 0;
        }
      }
    }
    d2_ClickId = -1;
    if (lobby_StatePtr[1] != 0) {
      if (cm_LobbyAllReady() != 0)
        sv_PopRequest = 1;
      else {
        slot = cm_LobbyRequestList();
        while (cm_GetSlotState(slot) == 0)
          sv_PumpNet();
        lobby_List = cm_LobbyPlayerList();
        lobby_ShowMyPlayer();
        lobby_ShowPlayers();
        lobby_ShowChat();
        lobby_StatePtr[1] = 0;
      }
    }
  } while (sv_RunFrame(lobby_Screen, 0x24087) != 0);
  d2_CloseView(lobby_Form);
  init_PlayerProfileData.status = 0x12;
  init_PlayerProfileData.job = lobby_Me->job;
  init_PlayerProfileData.sex = lobby_Me->sex;
  init_PlayerProfileData.faith = lobby_Me->faith;
  init_PlayerProfileData.coat = lobby_Me->coat;
  strcpy(init_PlayerProfileData.familyName, lobby_Me->familyName);
  strcpy(init_PlayerProfileData.firstName, lobby_Me->firstName);
  WritePrivateProfileStringA("Network", "Name", init_PlayerProfileData.firstName,
                             ai_OptionsFileArray);
  WritePrivateProfileStringA("Network", "Familienname",
                             init_PlayerProfileData.familyName, ai_OptionsFileArray);
  sprintf(text, "%d", init_PlayerProfileData.coat);
  WritePrivateProfileStringA("Network", "Wappen", text, ai_OptionsFileArray);
  sprintf(text, "%d", init_PlayerProfileData.sex);
  WritePrivateProfileStringA("Network", "Geschlecht", text, ai_OptionsFileArray);
  sprintf(text, "%d", init_PlayerProfileData.faith);
  WritePrivateProfileStringA("Network", "Glauben", text, ai_OptionsFileArray);
  sprintf(text, "%d", init_PlayerProfileData.job);
  WritePrivateProfileStringA("Network", "Beruf", text, ai_OptionsFileArray);
#ifdef DCP_TARGET_tl
  d2_HidePicture(); /* tl:0x578da9, the background picture (d2.c) */
#else
  lobby_Nothing();
#endif
  return ret;
}

char *itoa(int, char *, int);
char *strupr(char *);

/* 0x58a940, adds the lobby form's buttons: row 4 (sv_ButtonRow) the ready and character buttons into
   lobby_Buttons, row 8 the leave button; in the single-player mode (cm_GameNet.flags 0x7f) the character button
   is not clickable */
void lobby_AddButtons(void) {
  d2_SetForm(lobby_Form, 4);
  sv_ButtonRow(d2_LastWindow, 0, lobby_Buttons, 2, txt_Ptrs[TXT_LOBBY_BUTTONS],
               txt_Ptrs[TXT_LOBBY_BUTTONS + 1]);
  d2_SetForm(lobby_Form, 8);
  sv_ButtonRow(d2_LastWindow, 0, &lobby_LeaveButton, 1,
               txt_Ptrs[TXT_LOBBY_BUTTONS + 2]);
  if (cm_GameNet.flags == 0x7f)
    d2_Objs_ptr[lobby_Buttons[1]].clickDisabled = 1;
}
/* 0x58a9d0, adds the scroll buttons of the lobby's chat: the window of the form's part 5 scrolled by the
   buttons sv_CreateScrollButtons makes in part 6 (its p5 0x35); nothing while the form is not open */

void lobby_AddChatScroll(void) {
  int a;
  int b;
  int c;
  int s;

  if (lobby_Form != -1) {
    d2_SetForm(lobby_Form, 5);
    s = d2_LastWindow;
    d2_SetForm(lobby_Form, 6);
    sv_CreateScrollButtons(0, 0, d2_LastWindow, s, 0x35, &a, &b, &c);
  }
}
/* 0x58aa30, shows the city of the network game on part 2 of the lobby form: the city's emblem picture
   "_STADTWAPPEN_<NAME>" (upcased; "_STADTWAPPEN_BERLIN" when there is none), right of it the city name and
   below that the label TXT_LOBBY_CITY_INFO + 2 with the game's player count */

void lobby_ShowCity(void) {
  char name[256];
  char pic[256];
  char city[256];
  int obj;
  int x;
  int players;

  d2_SetForm(lobby_Form, 2);
  io_PrintText((intptr_t)"$C");
  /* @original: both arms are the same code (each with its own players read: the callee-saved pushes stay
     in the prologue) */
  if (cm_GameNet.flags == 0x3f) {
    strcpy(name, cm_GameNet.info.game.name);
    strcpy(city, cm_GameNet.info.game.name);
    strupr(name);
    players = cm_GameNet.info.game.players;
  } else {
    strcpy(name, cm_GameNet.info.game.name);
    strcpy(city, cm_GameNet.info.game.name);
    strupr(name);
    players = cm_GameNet.info.game.players;
  }
  sprintf(pic, "_STADTWAPPEN_%s", name);
  obj = d2_FindPic(pic);
  if (obj == -1)
    obj = d2_FindPic("_STADTWAPPEN_BERLIN");
  obj = d2_WinOpenPic(5, 5, obj, d2_LastWindow);
  x = d2_Objs_ptr[obj].w + 0xf;
  obj = d2_CreateWinText(x, 0x19, city, d2_LastWindow);
  sprintf(name, "%s: %d", txt_Ptrs[TXT_LOBBY_CITY_INFO + 2], players);
  d2_CreateWinText(x, d2_Objs_ptr[obj].h + 0x1b, name, d2_LastWindow);
}
/* 0x58aba0, the current player's info window (384 B): the coat of the player's lobby record, control 3 of the
   lobby form and the chart picture of the coat (5, 10); below the picture the honour title of the sex with the
   first and family name, then the profession and the faith lines, each through "%s: %s" */

void lobby_ShowMyPlayer(void) {
  char text[256];
  char *u;
  CMLOBBYPLAYER *p;
  int id;
  int x;
  int y;
  int dy;

  p = cm_LobbyFindPlayer(lobby_List[lobby_MyRow + 1]);
  if (p != 0)
    lobby_Player.coat = p->coat;
  d2_SetForm(lobby_Form, 3);
  io_PrintText((intptr_t)"$C");
  id = d2_WinOpenPic(5, 10, lobby_Player.coat + 0x59a, d2_LastWindow);
  x = d2_Objs_ptr[id].w + 0xf;
  if (lobby_Player.sex == 0)
    u = txt_Ptrs[TXT_TITEL_MAENNLICH + 1];
  else
    u = txt_Ptrs[TXT_TITEL_WEIBLICH + 1];
  sprintf(text, "%s %s %s", u, lobby_Player.firstName, lobby_Player.familyName);
  y = 10;
  id = d2_CreateWinText(x, y, text, d2_LastWindow);
  dy = d2_Objs_ptr[id].h + 2;
  y += dy;
  if (lobby_Player.sex == 1)
    u = txt_Ptrs[TXT_BERUFE_WEIBLICH + lobby_Player.job];
  else
    u = txt_Ptrs[TXT_BERUFE_MAENNLICH + lobby_Player.job];
  sprintf(text, "%s: %s", txt_Ptrs[TXT_LOBBY_PLAYER_INFO + 2], u);
  d2_CreateWinText(x, y, text, d2_LastWindow);
  sprintf(text, "%s: %s", txt_Ptrs[TXT_LOBBY_PLAYER_INFO + 3],
          txt_Ptrs[TXT_RELIGION + lobby_Player.faith]);
  y += dy;
  d2_CreateWinText(x, y, text, d2_LastWindow);
}
/* 0x58ad20, waits for the lobby player list: cm_LobbyRequestList's slot until cm_GetSlotState answers, then
   lobby_List = cm_LobbyPlayerList(); each of the entries 1 .. 8 with a player is requested
   (cm_LobbyRequestPlayer) and the last one's slot awaited (cm_GetSlotState) */

#ifdef DCP_TARGET_tl /* the TL's version of this unit */
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 39's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (between lobby_ShowMyPlayer and lobby_FetchPlayers) are ours, the
   minimum that has the fitted key (224, 34): 11 stores through p, 34 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_lobby_1(int *p, int a) {
  p[0] = a;
  p[1] = a;
  p[2] = a;
  p[3] = a;
  p[4] = a;
  p[5] = a;
  p[6] = a;
  p[7] = a;
  p[8] = a;
  p[9] = a;
  p[10] = a;
  gm_GoodBld[0] = a;
  gm_GoodBld[1] = a;
  gm_GoodBld[2] = a;
  gm_GoodBld[3] = a;
  gm_GoodBld[4] = a;
  gm_GoodBld[5] = a;
  gm_GoodBld[6] = a;
  gm_GoodBld[7] = a;
  gm_GoodBld[8] = a;
  gm_GoodBld[9] = a;
  gm_GoodBld[10] = a;
  gm_GoodBld[11] = a;
  gm_GoodBld[12] = a;
  gm_GoodBld[13] = a;
  gm_GoodBld[14] = a;
  gm_GoodBld[15] = a;
  gm_GoodBld[16] = a;
  gm_GoodBld[17] = a;
  gm_GoodBld[18] = a;
  gm_GoodBld[19] = a;
  gm_GoodBld[20] = a;
  gm_GoodBld[21] = a;
  gm_GoodBld[22] = a;
  gm_GoodBld[23] = a;
  gm_GoodBld[24] = a;
  gm_GoodBld[25] = a;
  gm_GoodBld[26] = a;
  gm_GoodBld[27] = a;
  gm_GoodBld[28] = a;
  gm_GoodBld[29] = a;
  gm_GoodBld[30] = a;
  gm_GoodBld[31] = a;
  gm_GoodBld[32] = a;
  gm_GoodBld[33] = a;
}
#endif
void lobby_FetchPlayers(void) {
  int h;
  int r;
  int i;

  h = cm_LobbyRequestList();
  while (cm_GetSlotState(h) == 0)
    sv_PumpNet();
  lobby_List = cm_LobbyPlayerList();
  r = -1;
  for (i = 1; i < 9; i++)
    if (lobby_List[i] != 0)
      r = cm_LobbyRequestPlayer(lobby_List[i]);
  if (r != -1)
    while (cm_GetSlotState(r) == 0)
      sv_PumpNet();
}
/* 0x58ada0, the player list window (432 B): control 1 of the lobby form and its text; for each of the eight
   list records a chart picture of the coat (5, y) and a line below it (x + 10) with the honour title of the sex,
   the first and family name and, for a ready player, the ready mark; the control id goes into lobby_Rows, y grows
   by the control height; the line of this player (lobby_Me) sets lobby_MyRow, the other lines are made
   selectable (interactive, style 3) and the line the chat goes to is checked */

void lobby_ShowPlayers(void) {
  char text[256];
  char *u;
  CMLOBBYPLAYER *p;
  int y;
  int i;
  int id;

  y = 10;
  d2_SetForm(lobby_Form, 1);
  io_PrintText((intptr_t)"$C");
  for (i = 0; i < 8; i++) {
    p = cm_LobbyFindPlayer(lobby_List[i + 1]);
    if (p == 0)
      continue;
    id = d2_WinOpenPic(5, y, p->coat + 0x59a, d2_LastWindow);
    if (!p->sex)
      u = txt_Ptrs[TXT_TITEL_MAENNLICH + 1];
    else
      u = txt_Ptrs[TXT_TITEL_WEIBLICH + 1];
    sprintf(text, "%s %s %s ", u, p->firstName, p->familyName);
    if (p->ready != 0)
      strcat(text, txt_Ptrs[TXT_LOBBY_READY]);
    d2_CreateWinText(d2_Objs_ptr[id].w + 10, y, text, d2_LastWindow);
    y = y + 5 + d2_Objs_ptr[id].h;
    lobby_Rows[i] = id;
    if (p == lobby_Me) {
      lobby_MyRow = i;
    } else {
      d2_Objs_ptr[id].interactive = 1;
      d2_Objs_ptr[id].style = 3;
    }
    if (lobby_ToChat == p->id)
      d2_Objs_ptr[id].checked = 1;
  }
}

/* 0x58af50, the choose-player window "Menu\CHOOSEPLAYER" of the network lobby: loads the "Network" profile
   (name, family name, coat of arms, sex, faith) into init_PlayerProfileData, shows the two name inputs, the sex
   and faith button rows and the eight coats of arms (the ones other lobby players hold are disabled), then
   steps through them (state 0 .. 5: Enter takes a name, a click a button, the coat ends it; escape, a right
   click or the exit button go one step back or leave); writes the profile back and returns 1 when the player
   was chosen */

int lobby_ChoosePlayer(unsigned mask, int b) {
  char num[48];
  char town[256];
  int coats[8];
  int row[4];
  int male;
  int female;
  int faith0;
  int faith1;
  int win;
  int firstIn;
  int familyIn;
  int exitBtn;
  int coatGroup;
  int sexGroup;
  int faithGroup;
  int ret;
  int state;
  int perRow;
  int i;
  int id;
  int h;
  CMLOBBYPLAYER *p;
  char redraw;

  redraw = 1;
  ret = 0;
  state = 0;
  GetPrivateProfileStringA("Network", "Name", "Vorname",
                           init_PlayerProfileData.firstName, 0x20, ai_OptionsFileArray);
  GetPrivateProfileStringA("Network", "Familienname", "Nachname",
                           init_PlayerProfileData.familyName, 0x20, ai_OptionsFileArray);
  init_PlayerProfileData.coat =
      GetPrivateProfileIntA("Network", "Wappen", 0, ai_OptionsFileArray) + 0x59a;
  init_PlayerProfileData.sex =
      GetPrivateProfileIntA("Network", "Geschlecht", 0, ai_OptionsFileArray);
  init_PlayerProfileData.faith =
      GetPrivateProfileIntA("Network", "Glauben", 0, ai_OptionsFileArray);
  win = d2_OpenForm(0, 0, "Menu\\CHOOSEPLAYER");
  d2_CentreViewWindows(win);
  io_TownDisplayName(cm_GameNet.info.game.name, town);
  d2_SetForm(win, 1);
  io_PrintText(TXT_M0_PERSOENLICH_VORNAME, town);
  firstIn = d2_GetWinObj(win, 1,
                         io_PrintText(TXT_M0_PERSOENLICH_VORNAME + 1,
                                      TXT_M0_PERSOENLICH_VORNAME_SUB0));
  d2_SetForm(win, 2);
  familyIn = d2_GetWinObj(win, 2,
                          io_PrintText(TXT_M0_PERSOENLICH_VORNAME + 2,
                                       TXT_M0_PERSOENLICH_VORNAME_SUB1));
  d2_SetForm(win, 3);
  io_PrintText(TXT_M0_PERSOENLICH_GESCHLECHT);
  sv_ButtonRow(d2_LastWindow, 0x1c, row, 2,
               txt_Ptrs[TXT_M0_PERSOENLICH_GESCHLECHT + 1],
               txt_Ptrs[TXT_M0_PERSOENLICH_GESCHLECHT + 2]);
  male = row[0];
  female = row[1];
  d2_SetForm(win, 4);
  io_PrintText(TXT_M0_PERSOENLICH_GLAUBE);
  sv_ButtonRow(d2_LastWindow, 0x1c, row, 2,
               txt_Ptrs[TXT_M0_PERSOENLICH_GLAUBE + 1],
               txt_Ptrs[TXT_M0_PERSOENLICH_GLAUBE + 2]);
  faith0 = row[0];
  faith1 = row[1];
  d2_SetForm(win, 5);
  io_PrintText(TXT_M0_PERSOENLICH_WAPPEN);
  perRow = (d2_WinsTbl[d2_LastWindow].w - 0x20) / 0x30;
  coatGroup = d2_CreateRadioGroup(0);
  for (i = 0; i < 8; i++) {
    id = d2_WinOpenPic((i % perRow) * 0x30 + 0x50, (i / perRow) * 0x30 + 0x20,
                       i + 0x59a, d2_LastWindow);
    coats[i] = id;
    d2_Objs_ptr[id].checkable = 1;
    d2_Objs_ptr[id].checked = 0;
    d2_Objs_ptr[id].highlighted = 0;
    d2_Objs_ptr[id].greyed = 1;
    d2_Objs_ptr[id].style = 3;
    d2_RadioAdd(coatGroup, id);
  }
  d2_SetForm(win, 6);
  exitBtn = d2_GetWinObj(win, 6, io_PrintText(TXT_BUTTON_ZURUECK));
  d2_SetObjValue(firstIn, init_PlayerProfileData.firstName);
  d2_SetObjValue(familyIn, init_PlayerProfileData.familyName);
  for (i = 0; i < 8; i++)
    if (d2_Objs_ptr[coats[i]].pic == init_PlayerProfileData.coat) {
      d2_RadioSelect(coatGroup, i);
      break;
    }
  d2_SetObjMax(firstIn, 0xc);
  d2_SetObjMax(familyIn, 0xc);
  sexGroup = d2_CreateRadioGroup(2, male, female);
  d2_RadioSelect(sexGroup, init_PlayerProfileData.sex);
  faithGroup = d2_CreateRadioGroup(2, faith0, faith1);
  d2_RadioSelect(faithGroup, init_PlayerProfileData.faith);
  d2_ClearInput();
  dii_Last = 0;
  /* the coats of arms the other lobby players hold cannot be taken */
  for (i = 0; i < 8; i++)
    d2_Objs_ptr[coats[i]].clickDisabled = 0;
  for (i = 1; i < 9; i++) {
    if (lobby_List[i] == 0)
      continue;
    p = cm_LobbyFindPlayer(lobby_List[i]);
    if (p == 0 || p->id == 0 || p == lobby_Me)
      continue;
    d2_Objs_ptr[coats[p->coat]].clickDisabled = 1;
    if (d2_Objs_ptr[coats[p->coat]].checked != 0) {
      d2_Objs_ptr[coats[p->coat]].checked = 0;
      d2_Objs_ptr[coats[lobby_Me->coat]].checked = 1;
    }
  }
  do {
    if (lobby_StatePtr[1] != 0) {
      /* a lobby message came in: fetch the player list again */
      lobby_StatePtr[1] = 0;
      h = cm_LobbyRequestList();
      while (cm_GetSlotState(h) == 0)
        sv_PumpNet();
      lobby_List = cm_LobbyPlayerList();
      for (i = 0; i < 8; i++)
        d2_Objs_ptr[coats[i]].clickDisabled = 0;
      for (i = 0; i < 8; i++) {
        if (lobby_List[i + 1] == 0)
          continue;
        p = cm_LobbyFindPlayer(lobby_List[i + 1]);
        if (p == 0 || p->id == 0 || p == lobby_Me)
          continue;
        d2_Objs_ptr[coats[p->coat]].clickDisabled = 1;
        d2_Objs_ptr[coats[p->coat]].checked = 0;
      }
    }
    if (dm_L.rup != 0 || (d2_ClickId != -1 && d2_PointerObj == exitBtn) ||
        dii_Last == DIK_ESCAPE) {
      /* back one step, or leave from the first */
      if (state == 0) {
        sv_PopRequest = 1;
      } else {
        state--;
        redraw = 1;
      }
    }
    if (redraw) {
      for (i = 0; i < 5; i++) {
        id = d2_GetWinObj(win, 0, i);
        if (i <= state)
          d2_EnableObject(id, 1);
        else
          d2_EnableObject(id, 0);
      }
      if (state == 0)
        d2_FocusInput(firstIn);
      else if (state == 1)
        d2_FocusInput(familyIn);
      redraw = 0;
    }
    if (state == 0) {
      if (dii_Last == DIK_RETURN) {
        strcpy(init_PlayerProfileData.firstName, (char *)d2_GetObjValue(firstIn));
        state = 1;
        redraw = 1;
        dii_Last = 0;
      }
    } else if (state == 1) {
      if (dii_Last == DIK_RETURN) {
        strcpy(init_PlayerProfileData.familyName, (char *)d2_GetObjValue(familyIn));
        state = 2;
        redraw = 1;
        dii_Last = 0;
      }
    } else if (state == 2) {
      d2_MenuNavigate(sexGroup);
      if (d2_ClickId != -1) {
        if (d2_PointerObj == male) {
          init_PlayerProfileData.sex = 0;
          state = 3;
          redraw = 1;
        } else if (d2_PointerObj == female) {
          init_PlayerProfileData.sex = 1;
          state = 3;
          redraw = 1;
        }
      }
    } else if (state == 3) {
      d2_MenuNavigate(faithGroup);
      if (d2_ClickId != -1) {
        if (d2_PointerObj == faith1) {
          init_PlayerProfileData.faith = 1;
          state = 4;
          redraw = 1;
        } else if (d2_PointerObj == faith0) {
          init_PlayerProfileData.faith = 0;
          state = 4;
          redraw = 1;
        }
      }
    } else if (state == 4) {
      d2_MenuNavigate(coatGroup);
      if (dii_Last == DIK_RETURN) {
        state = 5;
        redraw = 1;
      }
      if (d2_ClickId >= 0x59a && d2_ClickId < 0x5a2) {
        /* a coat was clicked: clear the others */
        for (i = 0; i < 8; i++) {
          if (&d2_Objs_ptr[coats[i]] != d2_ClickObj) {
            d2_Objs_ptr[coats[i]].checked = 0;
            d2_Objs_ptr[coats[i]].highlighted = 0;
            d2_Objs_ptr[coats[i]].greyed = 1;
          }
        }
        state++;
      }
    } else if (state == 5) {
      init_PlayerProfileData.tool1 = 0;
      init_PlayerProfileData.tool2 = 0;
      init_PlayerProfileData.status = 0x12;
      init_PlayerProfileData.coat =
          d2_Objs_ptr[d2_arRadios[coatGroup].objs[d2_arRadios[coatGroup].sel]].pic;
      /* both arms are 1 in the original too: it keeps the test of ai_MissionMode and the load of b
         and then stores 1 either way */
      if (ai_MissionMode == -1 || b)
        ret = 1;
      else
        ret = 1;
      sv_PopRequest = 1;
    }
  } while (sv_RunFrame(main_ChoosePlayer, mask) != 0);
  d2_RadioClear(sexGroup);
  d2_RadioClear(faithGroup);
  d2_RadioClear(coatGroup);
  d2_CloseView(win);
  WritePrivateProfileStringA("Network", "Name", init_PlayerProfileData.firstName,
                             ai_OptionsFileArray);
  WritePrivateProfileStringA("Network", "Familienname",
                             init_PlayerProfileData.familyName, ai_OptionsFileArray);
  itoa(init_PlayerProfileData.coat - 0x59a, num, 10);
  WritePrivateProfileStringA("Network", "Wappen", num, ai_OptionsFileArray);
  itoa(init_PlayerProfileData.sex, num, 10);
  WritePrivateProfileStringA("Network", "Geschlecht", num, ai_OptionsFileArray);
  itoa(init_PlayerProfileData.faith, num, 10);
  WritePrivateProfileStringA("Network", "Glauben", num, ai_OptionsFileArray);
  return ret;
}
#ifndef DCP_TARGET_tl /* the TL defines it in main.c (tl:0x524540, before main_ChoosePlayer) */
/* 0x58b880, the choose-profession window (496 B): opens "Menu\CHOOSEPROFESSION" with its text and a radio
   group of eleven profession buttons (the kinds 1 .. 7, 0xb, 0xd .. 0xf) at (i % 3) * 0x60 + 100,
   ((i / 3) * 5 + 5) * 0x10, each the picture kind + 0x5a1 captioned with the profession name, interactive,
   style 3; the frame loop navigates the radio group and a click on one of the buttons stores its
   gm_TitleNumber into init_PlayerProfileData.job, raises sv_PopRequest and returns 1 */

int lobby_ChooseProfession(int param) {
  int ids[22];
  int win;
  int obj;
  int ret;
  int i;
  int id;

  ret = 0;
  ids[0] = 1;
  ids[1] = 2;
  ids[2] = 3;
  ids[3] = 4;
  ids[4] = 5;
  ids[5] = 6;
  ids[6] = 7;
  ids[7] = 0xb;
  ids[8] = 0xd;
  ids[9] = 0xe;
  ids[10] = 0xf;
  win = d2_OpenForm(0, 0, "Menu\\CHOOSEPROFESSION");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 0);
  io_PrintText(TXT_M0_PERSOENLICH_BERUF);
  obj = d2_CreateRadioGroup(0);
  for (i = 0; i < 0xb; i++) {
    id = d2_WinOpenPic((i % 3) * 0x60 + 100, ((i / 3) * 5 + 5) * 0x10,
                       ids[i] + 0x5a1, d2_LastWindow);
    ids[i + 0xb] = id;
    d2_Objs_ptr[id].interactive = 1;
    d2_Objs_ptr[id].style = 3;
    strcpy(d2_Objs_ptr[id].caption, txt_Ptrs[TXT_BERUFE_KLASSENNAME + ids[i]]);
    d2_Objs_ptr[id].capfont = 0x56;
    d2_RadioAdd(obj, id);
  }
  d2_ClickId = -1;
  if (sv_RunFrame(lobby_ChooseProfession, param)) {
    do {
      d2_MenuNavigate(obj);
      if (d2_ClickId != -1) {
        for (i = 0; i < 0xb; i++) {
          if (d2_PointerObj == ids[i + 0xb]) {
            init_PlayerProfileData.job = gm_TitleNumber(ids[i], 1);
            sv_PopRequest = 1;
            ret = 1;
            break;
          }
        }
      }
    } while (sv_RunFrame(lobby_ChooseProfession, param));
  }
  d2_RadioClear(obj);
  d2_CloseView(win);
  return ret;
}
#endif
/* 0x58ba70, prints the lobby chat into control 5 of the lobby form: one line per chat record (cm_LobbyChatFirst /
   cm_LobbyChatNextLine) in the colour of the sender's coat of arms (cm_LobbyFindPlayer, 9 for an unknown sender),
   "name: text" for a line to everybody, "name (TXT_LOBBY_MSG_PRIVATE): text" for a private line to or from this player
   (a private line between others prints the previous text again); when lines came in since the last call and the
   chat box overflows, its content grows by a line (0x18) and scrolls to the end */

void lobby_ShowChat(void) {
  char text[352];
  G18LOG *p;
  CMLOBBYPLAYER *from;
  int id;
  int height;

  id = -1;
  p = cm_LobbyChatFirst();
  d2_SetForm(lobby_Form, 5);
  height = d2_WinsTbl[d2_LastWindow].contentHeight;
  io_PrintText((intptr_t)"$C");
  lobby_ChatNewest = 0;
  while (p != 0) {
    lobby_ChatNewest++;
    from = cm_LobbyFindPlayer(p->id);
    if (from != 0 && from->id == p->id)
      id = from->coat;
    else
      id = 9;
    if (p->to != 0) {
      if ((lobby_Me != 0 && p->to == lobby_Me->id) || p->id == lobby_Me->id)
        sprintf(text, "$%dFF%s (%s): %s$A", id, p->name,
                txt_Ptrs[TXT_LOBBY_MSG_PRIVATE], p->text);
    } else {
      sprintf(text, "$%dFF%s: %s$A", id, p->name, p->text);
    }
    id = io_PrintText((intptr_t)text);
    p = cm_LobbyChatNextLine();
  }
  if (lobby_ChatNewest > lobby_ChatShown && id >= 0 &&
      height > d2_WinsTbl[d2_LastWindow].h) {
    lobby_ChatShown = lobby_ChatNewest;
    d2_WinsTbl[d2_LastWindow].contentHeight = height + 0x18;
    d2_WinsTbl[d2_LastWindow].scrollY =
        d2_WinsTbl[d2_LastWindow].contentHeight - d2_WinsTbl[d2_LastWindow].h;
    d2_ScrollWindow(d2_LastWindow);
  }
}

/* unlinked: an empty function; LINK folds it (/OPT:ICF) into d3io_NoopCallback, 0x44ee40, where the original's
   calls of it in lobby_Screen (no push) point */
void lobby_Nothing(void) {}
