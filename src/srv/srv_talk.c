/* srv_talk.c (server.dll) -- an object of server.dll none of whose code survived the link (/OPT:REF): only its
   initialised .data is left. Its one datum, the 40 bytes "This is Gilde talking, can you hear me?" at
   server:0x10027ab0, sits after zutil's literals ("stream end", 0x10027aa0) and before server_main's plain .data
   (srv_GamePath 0x10027ad8): a plain datum after a string run starts a new object, and an object's .data is its
   plain block first, so it is neither zutil's nor server_main's. No instruction or pointer of the image refers to
   it (a removed function sent it, by its text a connection test); a string literal (a COMDAT) nobody refers to
   would have gone with its function, so it is a named array. The Rich header's Utc12_2_C count (37) has room for
   this object and net.obj (mem < net < trees). The file's name and the datum's name are ours. */

/* the datum starts 8-aligned at 0x10027ab0 (4 zero bytes after zutil's last literal at 0x10027aa0 + 11); cl gives a
   char[40] 4-byte alignment, an 8-byte member 8: the union is our guess at a type that keeps the image's place */
union {
  char text[40];
  double align8;
} srv_TalkText = {"This is Gilde talking, can you hear me?"}; /* server:0x10027ab0, no surviving instruction or pointer refers to it: data of functions /OPT:REF removed */
