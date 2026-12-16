/* The text pointer table and the indices of its named texts (the source of truth; edit by hand).

   The original's 0x143a1c0 is char *txt_Ptrs[0x4800]: txt_LoadTextFile stores into slot i the address of text i
   in its file's buffer, and the game reads a text as txt_Ptrs[i] (io_PrintText / txt_Format take the index
   itself). The first 122 slots are the d2 engine's strings (d2.c reads txt_Ptrs[k] too).

   The names are the original's: each compiled text file (Resources/textbin_german.bin, the .res files that
   die_gilde_add_on_text.def includes) stores per slot its key "_GROUP+n", and txt_OpenText wrote the header
   die_gilde_add_on_text.h as "#define _GROUP <first slot>" per group. TXT_GROUP here is that define (the key
   without its leading '_'), and slot n of a group is read txt_Ptrs[TXT_GROUP + n]; a group's slots are
   contiguous. The comment quotes the group's first text (German, cut at 60 characters) and what the code does
   with it. Some groups are the base of a table of groups with a fixed stride: TXT_OBJ_KEIN_OBJEKT_NAME holds
   two slots per object kind (the name at TXT_OBJ_KEIN_OBJEKT_NAME + 2 * kind), TXT_GEB_KEIN_GEBAEUDE_NAME
   fourteen per building kind (the kind's name at TXT_GEB_KEIN_GEBAEUDE_NAME + 14 * kind, its pool two slots
   after: TXT_GEB_KEIN_GEBAEUDE_POOL). Listed are the groups the code names by a fixed index: in txt_Ptrs[..], in the text ids it passes to
   io_PrintText / txt_Format ("a text id or a string", the id itself) and to the tokens that take one ("%s",
   "%t", "%mt"), and wherever such an id is kept before (locals, record fields, the static tables
   ai_MissionTypes, ai_WeaponRecords, ai_DomizilTable). */
#ifndef TXT_VIEWS_H
#define TXT_VIEWS_H

extern char *txt_Ptrs[0x4800]; /* 0x143a1c0, each text in its file's buffer */

#define TXT_TECHTREE_UEBERSCHRIFT 0x19 /* "Erweitert %E %4s!" */
#define TXT_TECHTREE_MB                                                        \
  0x1a /* "$A$BWollt Ihr für %T %E %4G um %u %4s erweiteren?$N$B%ia[..." */
#define TXT_TECHTREE_MB_STADT                                                  \
  0x1c /* "$A$BWollt Ihr für %T %b %4G um %u %4s erweiteren?$N$B%ia[..." */
#define TXT_TECHTREE_FEEDBACK                                                  \
  0x1e /* "In dieser Ausbaustufe ist kein Upgrade möglich!" */
#define TXT_TOOLTIP_OBJEKTE_KOSTENUNDBAUZEIT                                   \
  0x1f                                         /* "Preis: %T (normal %T)$N" */
#define TXT_TOOLTIP_OBJEKTE_AUSWIRKUNGEN 0x24  /* "Auswirkung: " */
#define TXT_TOOLTIP_OBJEKTE_ROHSTOFFE 0x25     /* "Nötige Rohstoffe:$N$2>" */
#define TXT_TOOLTIP_OBJEKTE_HERSTELLER 0x26    /* "Hersteller:$N$2>" */
#define TXT_TOOLTIP_GEBAEUDE_UEBERSCHRIFT 0x27 /* "%s (Stufe %s)" */
#define TXT_TOOLTIP_GEBAEUDE_KOSTENUNDBAUZEIT 0x28 /* "$0>Preis: $3>%T$A" */
#define TXT_TOOLTIP_GEBAEUDE_LEVEL 0x2a     /* "$0>Ausbaustufe: $3>%s$A" */
#define TXT_TOOLTIP_PERSONEN_ALTER 0x2b     /* "$0>Alter:$3>%i$A" */
#define TXT_TOOLTIP_PERSONEN_BERUF 0x2c     /* "$0>Beruf:$3>%s (%i. Grad)$A" */
#define TXT_TOOLTIP_PERSONEN_AMT 0x2d       /* "$0>Ämter:" */
#define TXT_TOOLTIP_PERSONEN_VERMOEGEN 0x2e /* "$0>Vermögen:$3>%T$A" */
#define TXT_TOOLTIP_PERSONEN_STAND 0x2f     /* "$0>Stand:$3>" */
#define TXT_TOOLTIP_PERSONEN_RELIGION 0x33  /* "$0>Religion:$3>%s$A" */
#define TXT_TOOLTIP_PERSONEN_KINDER 0x34    /* "$0>Kinder:" */
#define TXT_TOOLTIP_PERSONEN_TITEL 0x37     /* "$0>Titel:$3>%s$A" */
#define TXT_BESTIMMTER_ARTIKEL 0x38         /* "der" */
#define TXT_UNBESTIMMTER_ARTIKEL 0x3b       /* "ein" */
#define TXT_POSSESIVPRONOMEN_2TER_FALL_PLURAL 0x3e /* "euer" */
#define TXT_JAHRESZEITEN 0x4c                      /* "Frühling" */
#define TXT_MONATSNAMEN 0x50 /* "Januar" */
#define TXT_QUARTAL 0x5d                           /* "Jahr" */
#define TXT_LADETEXT 0x6b                          /* "Bitte warten!" */
#define TXT_FEEDBACK_KEINE_AP 0x74 /* "$2A$ZDazu fehlen Euch die nötigen %a!" */
#define TXT_FEEDBACK_KEIN_GELD 0x75 /* "$2AIhr besitzt nicht genügend %w!" */
#define TXT_FEEDBACK_MEISTER_SACHE 0x78 /* "$2ADarum kümmert sich %1N3!" */
#define TXT_FEEDBACK_KEINE_CD                                                  \
  0x79 /* "$2ABitte legen Sie die >Gilde<-CD ein!$N$2T%ia[Weiter]$A$..." */
#define TXT_FEEDBACK_NETWORK_WAIT                                              \
  0x7a /* "$2A$ZWarte auf andere Mitspieler..." */
#define TXT_FEEDBACK_VERKAUF_IN_BETRIEB                                        \
  0x7c                          /* "In %E %3s wurden für %T Waren erstanden." */
#define TXT_BUTTON_WEITER 0x7d  /* "%ia[Weiter]" */
#define TXT_BUTTON_ZURUECK 0x7e /* "%in[Zurück]" */
#define TXT_BUTTON_UEBERNEHMEN 0x7f /* "%ia[Übernehmen]" */
#define TXT_RUNDEN_ENDE 0x81 /* "$2AEs ist Zeit nach Hause zu gehen..." */
#define TXT_CURSORTEXT                                                         \
  0x83 /* "betreten"; what sv_DrawGateName appends to a gate's item name (a guess from the use); +1: what sv_DrawGateName appends to a room / building kind name (a guess from the use) */
#define TXT_NET_WAPPEN 0x85 /* "$Z$[Wählt ein neues Wappen$]" */
#define TXT_NET_GAME_SPEED                                                     \
  0x86 /* "Nur der Server kann die Spielgeschwindigkeit ändern."; the status text ai_SpeedKeys shows to a network client that presses a speed key (only the host sets the speed); its wording is unknown */
#define TXT_NET_ERROR 0x87 /* "$2A$ZEin Netzwerkfehler ist aufgetreten!" */
#define TXT_NET_SERVER_NO_ACCEPT                                               \
  0x88                        /* "$N$ZServer akzeptiert verbindung nicht" */
#define TXT_ABOUT_TO_DIE 0x89 /* "Ihr seid gerade dabei zu sterben..." */
#define TXT_SOELDNER                                                           \
  0x8a /* "Soeldner verwalten"; the hover text of the mercenary book ob_SOELDNERBUCH (ai_MercenaryBookContact); the wording is unknown */
#define TXT_BARDE_CONTACT                                                      \
  0x8b /* "Der Barde"; the name plate text of the market stand ob_TRIBUENE (ai_MarketStandListener) */
#define TXT_AMTS_CONTACT 0x8c /* "Amtsinformationen" */
#define TXT_GEB_SPIONAGE_CONTACT                                               \
  0x8d /* "Gebäude Infos"; the text the ub_INFORMATIONSPERGAMENT plate of the room 0x14c listener shows (ai_GuildHallListener); the wording is unknown */
#define TXT_BAUM_ZU_JUNG 0x8e /* "Der muß noch ein bißchen wachsen..." */
#define TXT_BAUM_FAELLEN 0x8f /* "%s fällen" */
#define TXT_M_VERSCHIEDENE_WOHNSITZ 0x9a /* "$Z$[Wählt einen Wohnsitz aus!$]" */
#define TXT_M_VERSCHIEDENE_BETRIEB 0x9b  /* "$Z$[Wählt einen Betrieb aus!$]" */
#define TXT_M_VERSCHIEDENE_OPFER 0x9c    /* "$Z$[Wählt Euer Opfer aus!$]" */
#define TXT_M_VERSCHIEDENE_KIND 0x9d     /* "$Z$[Wählt ein Kind aus!$]" */
#define TXT_M_VERSCHIEDENE_VERFEINDEN 0x9e /* "$Z$[Wählt das zweite Opfer!$]" */
#define TXT_M_VERSCHIEDENE_STAMMBAUM 0x9f  /* "$Z$[Euer Stammbaum$]" */
#define TXT_M_VERSCHIEDENE_GUNST 0xa0      /* "$Z$[Die Gunst von %1N3$]" */
#define TXT_M_VERSCHIEDENE_SPIELERAUSWAHL 0xa1 /* "$Z$[Spielerauswahl$]" */
#define TXT_M_VERSCHIEDENE_KAMMERAUSWAHL 0xa2  /* "$Z$[Kammerauswahl$]" */
#define TXT_M_VERSCHIEDENE_ABRECHNUNG 0xa3 /* "$LGebäudezustand:$R%i %%$N" */
#define TXT_M_VERSCHIEDENE_GELIEBTE 0xb4   /* "Eure Geliebte %1N2 ... " */
#define TXT_M_VERSCHIEDENE_WEITERE_GEBAEUDE                                    \
  0xb6 /* "... und %i weitere Gebäude$A" */
#define TXT_M_HANDEL_PRODUKTION_UEBERSCHRIFT 0xb7 /* "$Z$[Freie Produktion$]" */
#define TXT_M_HANDEL_PRODUKTION_ARBEITER_PRODUZIEREN 0xb8 /* "produziert" */
#define TXT_M_HANDEL_PRODUKTION_ARBEITER_ABBAUEN 0xba     /* "baut ab" */
#define TXT_M_HANDEL_PRODUKTION_ARBEITER_VEREDELN 0xbb    /* "veredelt" */
#define TXT_M_HANDEL_PRODUKTION_KEIN_SLOT_FREI                                 \
  0xbe /* "$N$ZIm Rohstofflager ist kein Slot mehr frei!" */
#define TXT_M_HANDEL_PRODUKTION_ROHSTOFF_FEHLT                                 \
  0xc0 /* "$N$ZDazu fehlen Euch die nötigen Rohstoffe!" */
#define TXT_M_HANDEL_ROHSTOFF_SUCHEN_UEBERSCHRIFT                              \
  0xc7 /* "$C$Z$[Rohstoffvorkommen suchen$]" */
#define TXT_M_HANDEL_ROHSTOFF_SUCHEN_TEXT                                      \
  0xc8 /* "$C %i %ii suchen$A nach neuen Vorkommen" */
#define TXT_M_HANDEL_ROHSTOFF_ABBAUEN_UEBERSCHRIFT                             \
  0xca /* "$C$Z$[Rohstoffe Abbauen$]" */
#define TXT_M_HANDEL_ROHSTOFF_VEREDLEN_UEBERSCHRIFT                            \
  0xcb /* "$C$Z$[Rohstoffe Veredeln$]" */
#define TXT_M_HANDEL_TRANSPORT_UEBERSCHRIFT                                    \
  0xcc /* "$Z$[Verladen & Transportieren$]" */
#define TXT_M_HANDEL_TRANSPORT_OPTIONEN 0xd1 /* "Kaufen" */
#define TXT_M_HANDEL_TRANSPORT_MB_KARREN_BESTELLEN                             \
  0xd8 /* "$Z$[Neuen Karren kaufen$]" */
#define TXT_M_HANDEL_TRANSPORT_CMD_BUY_TRANSPORT 0xdb /* "%ia[Karren kaufen]" */
#define TXT_M_HANDEL_TRANSPORT_MB_KARREN_VERKAUFEN                             \
  0xdc /* "$Y$Z$[Karren verkaufen$]$NWollt Ihr für %T %E %i %4s verk..." */
#define TXT_M_HANDEL_TRANSPORT_MB_KARREN_REPARIEREN                            \
  0xdd /* "$Y$Z$[Karren reparieren$]$NWollt Ihr für %T eine Reparatu..." */
#define TXT_M_HANDEL_TRANSPORT_ESKORTE 0xdf /* "Ohne Eskorte" */
#define TXT_M_HANDEL_TRANSPORT_MB_KEIN_FERNHANDEL                              \
  0xe9 /* "$NUm in andere Städte zu reisen, benötigt Ihr einen Ferha..." */
#define TXT_M_HANDEL_TRANSPORT_MB_FALSCHER_STAND                               \
  0xeb /* "%S werden hier nicht gehandelt... $AProbiert es an einem ..." */
#define TXT_M_HANDEL_TRANSPORT_MB_BONUS                                        \
  0xec /* "Durch Euer Verhandlungsgeschick spart Ihr %T" */
#define TXT_M_HANDEL_TRANSPORT_MB_GESCHLOSSEN                                  \
  0xee /* "%B %1G ist geschlossen!" */
#define TXT_M_HANDEL_TRANSPORT_MB_NICHT_AUS_INVENTORY                          \
  0xef /* "$2AGegenstände aus Eurem Inventarbeutel könnt Ihr nicht v..." */
#define TXT_M_HANDEL_TRANSPORT_MEISTER_KARREN                                  \
  0xf0 /* "Dieser Karren wird von einem Meister benutzt!" */
#define TXT_M_HANDEL_TRANSPORT_MB_ZUVIELE_KARREN                               \
  0xf1 /* "$Y$Z$[Neuen Karren kaufen$]$NIn diesem Gebäude sind berei..." */
#define TXT_M_HANDEL_TRANSPORT_MARKTSTAND 0xf2 /* "Rohstoffe" */
#define TXT_M_HANDEL_TRANSPORT_MB_WEGWERFEN                                    \
  0xf9 /* "$Y$Z$[Waren wegwerfen$]$NWollt Ihr die Waren wirklich weg..." */
#define TXT_M_HANDEL_LAGEROPTIONEN_UEBERSCHRIFT 0xfa /* "$ZLager erweitern" */
#define TXT_M_HANDEL_LAGEROPTIONEN_OPTIONEN 0xfb     /* "Lagerplatz bauen" */
#define TXT_M_HANDEL_LAGEROPTIONEN_RECHTER_BEREICH                             \
  0xfe /* "$C$Z$[Rohstofflager$]$N$LLagerplätze:$2T%i von max. %i.$A" */
#define TXT_M_HANDEL_LAGEROPTIONEN_RECHTER_BEREICH_ALLGEMEIN                   \
  0x104 /* "$C$Z$[Lager$]$N$LLagerplätze:$2T%i von max. %i.$A" */
#define TXT_M_HANDEL_LAGEROPTIONEN_MB_LAGERPLATZ_BAUEN                         \
  0x10b /* "$Y$Z$[Lagerplatz bauen$]$N" */
#define TXT_M_HANDEL_LAGEROPTIONEN_MB_KAPAZITAET_ERHOEHEN                      \
  0x113 /* "$Y$Z$[Lagerkapazität erhöhen$]$NWollt Ihr für %T die Kapa..." */
#define TXT_TITEL_MAENNLICH 0x114 /* ">Unfreier<" */
#define TXT_TITEL_WEIBLICH                                                     \
  0x11e /* ">Unfreie<"; +1: the honour title a female player's name line shows (the male one is TXT_TITEL_MAENNLICH + 1) */
#define TXT_BERUFE_MAENNLICH 0x130 /* "Kein Meistergrad" */
#define TXT_BERUFE_WEIBLICH                                                    \
  0x18f /* "Kein Meistergrad"; the female professions (the same job index as TXT_BERUFE_MAENNLICH) */
#define TXT_BERUFE_KLASSENNAME                                                 \
  0x1ee /* ""; the profession names the profession chooser shows, by kind */
#define TXT_PERSONAL_MAENNLICH 0x20d      /* "(Kein Personal - männlich)" */
#define TXT_PERSONAL_WEIBLICH 0x230       /* "(Kein Personal - weiblich)" */
#define TXT_AEMTER_MAENNLICH 0x253        /* "(Ohne Amt)" */
#define TXT_AEMTER_WEIBLICH 0x27b         /* "(Ohne Amt)" */
#define TXT_GILDENNAMEN 0x2a3 /* "Parfumeur" */
#define TXT_MAENNERNAMEN_DEUTSCH 0x2a7    /* "Adalger" */
#define TXT_FRAUENNAMEN_DEUTSCH 0x36c     /* "Agnes" */
#define TXT_NACHNAMEN_DEUTSCH 0x3ee       /* "Adaller" */
#define TXT_RELIGION_1517 0x483           /* "katholisch" */
#define TXT_RELIGION 0x486                /* "katholisch" */
#define TXT_GESCHLECHT 0x489              /* "männlich" */
#define TXT_RELIGION_KATHOLIKEN 0x48c     /* "Katholiken" */
#define TXT_NIEMAND 0x48d                 /* "Niemand" */
#define TXT_GEB_KEIN_GEBAEUDE_NAME 0x48e  /* "Kein Gebäude" */
#define TXT_GEB_KEIN_GEBAEUDE_HILFE 0x48f /* "Kein-Gebäude: Hilfetext..." */
#define TXT_GEB_KEIN_GEBAEUDE_POOL 0x490  /* "" */
#define TXT_GEB_MARKTPLATZ_NAME 0x624     /* "Markt~platz" */
#define TXT_GEB_KONTOR_NAME 0x870         /* "Kontor" */
#define TXT_GEB_KLASSEN 0x95e             /* "Andere Gebäude (NULLOBJEKT)" */
#define TXT_OBJ_KEIN_OBJEKT_NAME 0x9a8    /* "NULL - Kein Objekt" */
#define TXT_OBJ_KEIN_OBJEKT_HILFE 0x9a9 /* "NULL - Kein-Objekt: Hilfetext..." */
#define TXT_OBJ_PERSONALBUCH_NAME 0xa0c /* "Per~so~nal~buch" */
#define TXT_OBJ_INFORMATIONSPERGAMENT_NAME                                     \
  0xa5e /* "Infor~ma~tions~per~ga~ment"; the hover text of the contact_INFORMATION plate and of ob_INFORMATIONSPERGAMENT (both open ai_SpyReportsWindow) */
#define TXT_OBJ_MEISTERBRIEF_NAME 0xa82    /* "Meister~brief" */
#define TXT_OBJ_DAUMENSCHRAUBEN_NAME 0xb20 /* "Daumen~schraube" */
#define TXT_OBJ_TEICH_NAME 0xb64           /* "Teich" */
#define TXT_OBJ_FLIEGENGLAS_NAME 0xb66     /* "Fliegen~glas" */
#define TXT_OBJ_TERRARIUM_NAME 0xb6e       /* "Ter~rarium" */
#define TXT_OBJ_KARREN_NAME 0xc10          /* "Karren" */
#define TXT_OBJ_KARREN_GROSS_NAME 0xc14 /* "Pferde~karren" */
#define TXT_OBJ_GEHSTOCK_NAME 0xc5e /* "Geh~stock" */
#define TXT_OBJ_TUERRIEGEL_HILFE                                               \
  0xd71 /* "Eine scheinbar einfache Sicherung Eurer Eingangstür, und ..." */
#define TXT_OBJ_FLOETE_NAME 0xed6 /* "Flöte" */
#define TXT_OBJ_TRAUMGIFT_NAME 0xf18            /* "Traumgift" */
#define TXT_OBJ_SCHLAFTRUNK_NAME 0xf2a /* "Schlaftrunk" */
#define TXT_OBJ_LAEHMUNGSGIFT_NAME 0xf2c        /* "Lähmungsgift" */
#define TXT_OBJ_TYPEN 0xf60                     /* "Allgemein" */
#define TXT_OBJ_AUSWIRKUNGEN_NULL_NAME 0xf98    /* "Keine Auswirkung - NULL" */
#define TXT_OBJ_AUSWIRKUNGEN_NULL_HILFE                                        \
  0xf99 /* "HILFE: NULL - AUSWIRKUNG!!!" */
#define TXT_OBJ_AUSWIRKUNGEN_AP_PLUS_NAME 0xf9e /* "Bonus auf Eure $a" */
#define TXT_OBJ_AUSWIRKUNGEN_PLAUSCH_EFFEKT_NAME                               \
  0xfe0 /* "Pläuschchen halten" */
#define TXT_OBJ_SUB_BENUTZEN                                                   \
  0xfe3 /* "$A$Z$[%1s$]$2A%s$NWollt Ihr %b %4s...$N%ia[Benutzen]$A%in..." */
#define TXT_OBJ_SUB_BENUTZEN_NEIN                                              \
  0xfe4 /* "$A$Z$[%1s$]$2AIhr habt einen solchen Gegenstand bereits i..." */
#define TXT_OBJ_SUB_WIRKLICH_WEGWERFEN                                         \
  0xfe6 /* "$A$Z$[%1s$]$2AWollt Ihr %b %4s wirklich wegwerfen?$N%ia[J..." */
#define TXT_OBJ_SUB_KANN_NICHT_BENUTZT_WERDEN                                  \
  0xfe7 /* "$ZDieses Objekt kann nicht benutzt werden!" */
#define TXT_OBJ_SUB_FB_ERFOLG 0xfe8 /* "$A$Z$[Hurra!$]$A%s" */
#define TXT_OBJ_SUB_MB_OPFER_GEDICHT_ERFOLG                                    \
  0xfe9 /* "$A$Z$[Wundervolles Gedicht!$]$2A$BDenkt Euch, $8FF%1N3$9F..." */
#define TXT_OBJ_SUB_MB_OPFER_1_HASSTIRADE_ERFOLG                               \
  0xfea /* "$A$Z$[Beleidigendes Schreiben!$]$2A$BEin Bote überreicht ..." */
#define TXT_OBJ_SUB_MB_OPFER_2_HASSTIRADE_ERFOLG                               \
  0xfeb /* "$A$Z$[Fälschliche Beschuldigung!$]$2A$BIn Eurem Namen wur..." */
#define TXT_OBJ_SUB_MB_OPFER_BRIEF_AUS_ROM_ERFOLG                              \
  0xfec /* "$A$Z$[Brief aus Rom!$]$2A$BEs ist ein offener Brief aus R..." */
#define TXT_OBJ_SUB_MB_AMTSPERSON_BRIEF_AUS_ROM_ERFOLG                         \
  0xfed /* "$A$Z$[Brief aus Rom!$]$2A$BEs ist ein offener Brief aus R..." */
#define TXT_OBJ_SUB_MB_OPFER_BLUME_DER_ZWIETRACHT_ERFOLG                       \
  0xfee /* "$2A$Z$[Ein seltsamer Duft!$]$2AIhr bemerkt einen seltsame..." */
#define TXT_OBJ_SUB_MB_OPFER_MOSCHUSDUFT_ERFOLG                                \
  0xfef /* "$2A$Z$[Ein wunderbarer Duft!$]$2AIhr bemerkt einen verfüh..." */
#define TXT_OBJ_SUB_MB_LEBENSELEXIR_ERFOLGLOS                                  \
  0xff0 /* "$Z$[Nichts passiert!$]$2ADie einzige Wirkung, die dieser ..." */
#define TXT_OBJ_SUB_MB_OPFER_KROETENSCHLEIM                                    \
  0xff1 /* "$A$Z$[Oh je...!$]$2AIhr habt Euch irgendwie eine Krankhei..." */
#define TXT_OBJ_SUB_MB_OPFER_UNKENDUNK                                         \
  0xff2 /* "$Z$[Oh je...!$]$2AIn Eurem Gebäude >%1G< stinkt es auf ei..." */
#define TXT_OBJ_SUB_MB_TAETER_VERPRUEGELN                                      \
  0xff3 /* "$A$Z$[Wie ärgerlich!$]$2ADa das Opfer Eurer Schläger-Trup..." */
#define TXT_OBJ_SUB_MB_TAETER_ENTFUEHRUNG                                      \
  0xff4 /* "$A$Z$[Äußerst ärgerlich!$]$2ADa das Opfer Eurer Entführer..." */
#define TXT_OBJ_SUB_MB_OPFER_SCHAEDELBRAND_ERFOLG                              \
  0xff6 /* "$Y$Z$[Oh, diese Kopfschmerzen...!$]$NIhr hattet ein wenig..." */
#define TXT_OBJ_SUB_MB_OPFER_STARKBIER_ERFOLG                                  \
  0xff8 /* "$Z$[Nie wieder Dünnbier!$]$N$BIhr ward in eine Schänke ei..." */
#define TXT_OBJ_SUB_MB_OPFER_KNOCHENARMREIF                                    \
  0xffa /* "$N$Z$[Eine nette Aufmerksamkeit!$]$2A$B$8FF%1N3$9FF hat E..." */
#define TXT_OBJ_SUB_MB_OPFER_DUNKLER_VERFALL                                   \
  0xffb /* "$N$Z$[Eure Reflexe erlahmen!$]$2A$BMit Schrecken müßt Ihr..." */
#define TXT_OBJ_SUB_MB_OPFER_HEXERDOKUMENT_I                                   \
  0xffe /* "$Z$[Oh schändliche Hexerei!$]$2A$BJemand hat ein >Hexerdo..." */
#define TXT_OBJ_SUB_MB_OPFER_HEXERDOKUMENT_II                                  \
  0xfff /* "$Z$[Oh schändliche Hexerei!$]$2A$BJemand hat ein >Hexerdo..." */
#define TXT_OBJ_SUB_MB_OPFER_VOODOOPUPPE_ERFOLG                                \
  0x1008 /* "$Y$Z$[Ihr windet Euch vor Schmerzen!$]$N$BUrplötzlich füh..." */
#define TXT_OBJ_SUB_MB_OPFER_BRODEM_DER_VERGESSLICHKEIT_ERFOLG                 \
  0x100a /* "$N$Z$[Ihr werdet vergeßlich...!$]$2A$BSei es auf Nachläss..." */
#define TXT_OBJ_SUB_MB_OPFER_BRODEM_DER_BERSERKERWUT_ERFOLG                    \
  0x100b /* "$Z$[Ihr seht rot!$]$N$BGenug ist genug! Viel zu lange hab..." */
#define TXT_OBJ_SUB_MB_OPFER_BRODEM_DER_FAEULNIS_ERFOLG                        \
  0x100c /* "$Z$[Schlechte Nachrichten!$]$N$BIn %3E %3G ist ein Teil d..." */
#define TXT_OBJ_SUB_MB_OPFER_1_DUFT_DER_BLINDEN_EIFERSUCHT_ERFOLG              \
  0x100d /* "$Z$[Ihr seht rot!$]$N$B$8FF%1N3$9FF hat es endgültig zu w..." */
#define TXT_OBJ_SUB_MB_OPFER_2_DUFT_DER_BLINDEN_EIFERSUCHT_ERFOLG              \
  0x100e /* "$Z$[Ein wildes Handgemenge!$]$N$B$8FF%1N3$9FF verpaßt Euc..." */
#define TXT_OBJ_SUB_MB_OPFER_34_DUFT_DER_BLINDEN_EIFERSUCHT_ERFOLG             \
  0x100f /* "$Z$[Ein wildes Handgemenge!$]$N$B$8FF%1N3$9FF verpaßt $8F..." */
#define TXT_OBJ_SUB_MB_OPFER_DUFT_DER_MANIPULATION_VERPRUEGELN                 \
  0x1010 /* "$N$Z$[Ihr trefft einen Schlägertrupp!$]$2A$BEigentlich so..." */
#define TXT_OBJ_SUB_MB_OPFER_DUFT_DER_MANIPULATION_SABOTAGE                    \
  0x1011 /* "$N$Z$[Ihr trefft einen Saboteur!$]$2A$BEigentlich sollte ..." */
#define TXT_OBJ_SUB_MB_TAETER_DUFT_DER_MANIPULATION_VERPRUEGELN                \
  0x1012 /* "$N$Z$[Ihr werdet verprügelt...$]$2A$B...und das von dem S..." */
#define TXT_OBJ_SUB_MB_TAETER_DUFT_DER_MANIPULATION_SABOTAGE                   \
  0x1013 /* "$N$Z$[Und er kam nie wieder...$]$2A$BDer Saboteur, den Ih..." */
#define TXT_OBJ_ANWENDUNG_SILBERRING_ERKLAERUNG                                \
  0x101a /* "Wenn Ihr Euch einen Silberring auf den Finger steckt, erh..." */
#define TXT_OBJ_ANWENDUNG_SILBERKETTE_ERKLAERUNG                               \
  0x101e /* "Legt Ihr Euch eine feingliedrige Silberkette um den Hals,..." */
#define TXT_OBJ_ANWENDUNG_GOLDKETTE_ERKLAERUNG                                 \
  0x1022 /* "Euer Ansehen wird für die Dauer von 3 Runden bei allen Am..." */
#define TXT_OBJ_ANWENDUNG_GUERTEL_DER_METAPHYSIK_ERKLAERUNG                    \
  0x1024 /* "Wenn Ihr einen >Gürtel der Metaphysik< anlegt, fühlt Ihr ..." */
#define TXT_OBJ_ANWENDUNG_GEHSTOCK_ERKLAERUNG                                  \
  0x1026 /* "Wenn Ihr einen Gehstock benutzt, werdet Ihr lange Wegstre..." */
#define TXT_OBJ_ANWENDUNG_SCHUTZKREUZ_ERKLAERUNG                               \
  0x1028 /* "Wenn Ihr ein Schutzkreuz um den Hals tragt, wird Gottes s..." */
#define TXT_OBJ_ANWENDUNG_KAMM_ERKLAERUNG                                      \
  0x102a /* "Wenn Ihr einen Kamm für Eure Haartracht verwendet, steigt..." */
#define TXT_OBJ_ANWENDUNG_STAB_DES_EDELMANNS_ERKLAERUNG                        \
  0x102e /* "Benutzt Ihr einen >Stab des Edelmanns<, wenn Ihr durch di..." */
#define TXT_OBJ_ANWENDUNG_SCHLEIFSTEIN_ERKLAERUNG                              \
  0x1032 /* "Wenn Ihr einen Schleifstein auf einen Eurer Militär-Betri..." */
#define TXT_OBJ_ANWENDUNG_STEINKREISEL_ERKLAERUNG                              \
  0x1034 /* "Mit einem Steinkreisel kann Euer Kind, so es noch nicht e..." */
#define TXT_OBJ_ANWENDUNG_STEINSOLDAT_ERKLAERUNG                               \
  0x1036 /* "Wenn Euer Kind noch nicht erwachsen ist, und Ihr ihm eine..." */
#define TXT_OBJ_ANWENDUNG_SCHIEFERTAFEL_ERKLAERUNG                             \
  0x1038 /* "Mit einer Schiefertafel kann Euer Kind, so es noch nicht ..." */
#define TXT_OBJ_ANWENDUNG_DIAMANT_ERKLAERUNG                                   \
  0x103a /* "Tragt Ihr einen wertvollen Diamanten sichtbar an Eurer Ge..." */
#define TXT_OBJ_ANWENDUNG_GLUECKSSTEIN_ERKLAERUNG                              \
  0x103c /* "Wenn Ihr einmal kräftig an einem >Glücksstein< reibt, erh..." */
#define TXT_OBJ_ANWENDUNG_GEDICHT_ERKLAERUNG                                   \
  0x103e /* "Ein Gedicht ist ein wundervolles Geschenk, wenn Ihr es ei..." */
#define TXT_OBJ_ANWENDUNG_UEBER_TALENTE_I_ERKLAERUNG                           \
  0x1040 /* "Wenn Ihr eine solche Lektüre genau studiert, könnt Ihr ei..." */
#define TXT_OBJ_ANWENDUNG_HASSTIRADE_ERKLAERUNG                                \
  0x1042 /* "Wenn Ihr eine Haßtirade wider einen Eurer Konkurrenten ve..." */
#define TXT_OBJ_ANWENDUNG_BRIEF_AUS_ROM_ERKLAERUNG                             \
  0x1044 /* "Wenn Ihr einen >Brief aus Rom< wider einen Eurer Konkurre..." */
#define TXT_OBJ_ANWENDUNG_LAGERPLAN_ERKLAERUNG                                 \
  0x1046 /* "Wenn Ihr in Euren Betrieben eine Handwerksurkunde herumze..." */
#define TXT_OBJ_ANWENDUNG_UEBER_TALENTE_II_ERKLAERUNG                          \
  0x1048 /* "Wenn Ihr ein solches Buch genau studiert, könnt Ihr zwei ..." */
#define TXT_OBJ_ANWENDUNG_BLUME_DER_ZWIETRACHT_ERKLAERUNG                      \
  0x104a /* "Träufelt Ihr ein wenig dieses Wässerchens unbemerkt auf d..." */
#define TXT_OBJ_ANWENDUNG_DARTAGNANS_DUFT_ERKLAERUNG                           \
  0x104e /* "Tragt Ihr >Dartagnans Duft< vor einem Duell auf, so umgib..." */
#define TXT_OBJ_ANWENDUNG_MOSCHUSDUFT_ERKLAERUNG                               \
  0x1050 /* "Wenn Ihr diesen Duft auftragt, werdet Ihr im Ansehen der ..." */
#define TXT_OBJ_ANWENDUNG_HEILIGENDUFT_ERKLAERUNG                              \
  0x1052 /* "Mit diesem Dufte wird Euch die Aura eines Heiligen umgebe..." */
#define TXT_OBJ_ANWENDUNG_AUSDAUERTRANK_ERKLAERUNG                             \
  0x1056 /* "Wenn Ihr einen Ausdauertrank einnehmt, erhaltet Ihr 2 $a ..." */
#define TXT_OBJ_ANWENDUNG_LEBENSELEXIR_ERKLAERUNG                              \
  0x105a /* "Wer einen solchen Trank zu sich nimmt, kann mit einer gew..." */
#define TXT_OBJ_ANWENDUNG_KROETENSCHLEIM_ERKLAERUNG                            \
  0x105e /* "Verwendet Ihr Krötenschleim am Wohnsitz eines Eurer Konku..." */
#define TXT_OBJ_ANWENDUNG_UNKENDUNK_ERKLAERUNG                                 \
  0x1060 /* "Wenn Ihr Unkendung im Geschäft oder der Werkstatt eines E..." */
#define TXT_OBJ_ANWENDUNG_STARKBIER_ERKLAERUNG                                 \
  0x1066 /* "Wenn Ihr einer Euch unliebsamen Person das Starkbier zu t..." */
#define TXT_OBJ_ANWENDUNG_FAHNENBRAEU_PILSENER_ERKLAERUNG                      \
  0x1068 /* "Dieses köstliche Bier hinterläßt nach dem Genuß einen sol..." */
#define TXT_OBJ_ANWENDUNG_SCHAEDELBRAND_ERKLAERUNG                             \
  0x106a /* "Dieser Schnaps verursacht, so Ihr ihn heimlich ins Geträn..." */
#define TXT_OBJ_ANWENDUNG_KRAEUTERSCHNAPS_ERKLAERUNG                           \
  0x106c /* "Seid Ihr krank, und besitzt Ihr dieses Wundermittel, so k..." */
#define TXT_OBJ_ANWENDUNG_KNOCHENARMREIF_ERKLAERUNG                            \
  0x106e /* "Dieser Armreif kann einer Person gleichen Geschlechts ges..." */
#define TXT_OBJ_ANWENDUNG_SCHAEDELKERZE_ERKLAERUNG                             \
  0x1070 /* "Entzündet Ihr die Schädelkerze, so werden für die Dauer v..." */
#define TXT_OBJ_ANWENDUNG_HEXERDOKUMENT_I_ERKLAERUNG                           \
  0x1072 /* "Mit diesem schändlichen Schriftstück könnt Ihr bei dem vo..." */
#define TXT_OBJ_ANWENDUNG_DUNKLER_VERFALL_ERKLAERUNG                           \
  0x1074 /* "Dieses Pulver läßt die Reflexe eines Opfers so stark erla..." */
#define TXT_OBJ_ANWENDUNG_HEXERDOKUMENT_II_ERKLAERUNG                          \
  0x1076 /* "Mit diesem mächtigen Dokument könnt Ihr bei dem von Euch ..." */
#define TXT_OBJ_ANWENDUNG_NEKROMANTENROBE_ERKLAERUNG                           \
  0x1078 /* "Durch diese Robe erhaltet Ihr bei einem Prozeß wider Euch..." */
#define TXT_OBJ_ANWENDUNG_FLOETE_ERKLAERUNG                                    \
  0x107a /* "Wenn Ihr Euch entspannt und dabei auf der Flöte spielt, w..." */
#define TXT_OBJ_ANWENDUNG_WEIDENRUTE                                           \
  0x107c /* "Wenn Ihr mit einer Weidenrute bewaffnet in einen Eurer Be..." */
#define TXT_OBJ_ANWENDUNG_HYPNOSEPENDEL                                        \
  0x107e /* "Mit einem Hypnosependel könnt Ihr Waren aus gesperrten La..." */
#define TXT_OBJ_ANWENDUNG_DORNROESCHENSPINDEL                                  \
  0x1080 /* "Mit der Dornröschenspindel könnt Ihr bei einer Amtswahl e..." */
#define TXT_OBJ_ANWENDUNG_KRISTALLKUGEL_OBJEKT                                 \
  0x1082 /* "Einer Kristallkugel verhindert 4 Jahre lang böse Zufälle...." */
#define TXT_OBJ_ANWENDUNG_VOODOOPUPPE                                          \
  0x1084 /* "Die Voodoopuppe bleibt, einmal mit einem Haar oder Stoffe..." */
#define TXT_OBJ_ANWENDUNG_WARME_SOCKEN                                         \
  0x1086 /* "Mit warmen Socken ausgestattet, finden Eure Angestellten ..." */
#define TXT_OBJ_ANWENDUNG_WOLLUMHANG                                           \
  0x1088 /* "Ein Wollumhang schützt Euch für 2 Runden mit einer 50 pro..." */
#define TXT_OBJ_ANWENDUNG_LEDERWAMS                                            \
  0x108a /* "Wenn Ihr einen Lederwams anlegt, werdet Ihr für 5 Jahre v..." */
#define TXT_OBJ_ANWENDUNG_WAFFENROCK                                           \
  0x108c /* "Mit einem Waffenrock werdet Ihr, so Ihr ein Duell ausfech..." */
#define TXT_OBJ_ANWENDUNG_GOLDGEWIRKTE_SCHAERPE                                \
  0x108e /* "Wenn Ihr diese prächtige Schärpe anlegt, wird Euer Ansehe..." */
#define TXT_OBJ_ANWENDUNG_ZAUBERHUT                                            \
  0x1090 /* "Dieser etwas unüblich wirkende, spitz zulaufende Hut verl..." */
#define TXT_OBJ_ANWENDUNG_TRAUMGIFT                                            \
  0x1092 /* "Wenn Ihr einer unliebsamen Person unauffällig Traumgift i..." */
#define TXT_OBJ_ANWENDUNG_WAFFENGIFT                                           \
  0x1094 /* "Eine Phiole Waffengift reicht aus, um die Waffen Eurer Ma..." */
#define TXT_OBJ_ANWENDUNG_TRUNK_DER_ARBEITSFREUDE                              \
  0x1096 /* "Wenn Ihr den Angstellten in Euren Betrieben diesen Trunk ..." */
#define TXT_OBJ_ANWENDUNG_BRODEM_DER_VERGESSLICHKEIT                           \
  0x1098 /* "Diese kleine Rauchgranate läßt das Opfer augenblicklich e..." */
#define TXT_OBJ_ANWENDUNG_BRODEM_DER_VERGESSLICHKEIT_SPIELER_ERFOLG            \
  0x1099 /* "$2A$Z$8FF%1N3$9FF hat soeben einige Fähigkeiten im Talent..." */
#define TXT_OBJ_ANWENDUNG_BRODEM_DER_BERSERKERWUT                              \
  0x109a /* "Wenn Ihr diese kleine Glaskugel vor die Füße einer Person..." */
#define TXT_OBJ_ANWENDUNG_BRODEM_DER_BERSERKERWUT_SPIELER_ERFOLG               \
  0x109b /* "$A$Z$8FF%1N3$9FF stürmt in $8FF%2N3$9FF %1G und prügelt s..." */
#define TXT_OBJ_ANWENDUNG_BRODEM_DER_FAEULNIS                                  \
  0x109c /* "Die Phiole, in der dieser ätzende Dampf eingeschlossen is..." */
#define TXT_OBJ_ANWENDUNG_BRODEM_DER_FAEULNIS_SPIELER_ERFOLG                   \
  0x109d /* "$A$Z$8FF%1N3$9FF wird sich schwarz ärgern, weil im Lager ..." */
#define TXT_OBJ_ANWENDUNG_DUFT_DER_WILLFAEHRIGKEIT                             \
  0x109e /* "Wenn Ihr diesen Duft auftragt, bevor Ihr zu einer Abstimm..." */
#define TXT_OBJ_ANWENDUNG_DUFT_DER_BLINDEN_EIFERSUCHT                          \
  0x10a0 /* "Haltet Ihr Eurem Opfer diesen Duft unter die Nase, stürmt..." */
#define TXT_OBJ_ANWENDUNG_DUFT_DER_BLINDEN_EIFERSUCHT_SPIELER_ERFOLG           \
  0x10a1 /* "$Z$8FF%1N3$9FF stürmt ins Rathaus und beginnt die Schläge..." */
#define TXT_OBJ_ANWENDUNG_DUFT_DER_MANIPULATION                                \
  0x10a2 /* "Zwei Runden lang werden auf Euch angesetzten Schläger aug..." */
#define TXT_OBJ_ANWENDUNG_SCHLAFTRUNK                                          \
  0x10a4 /* "Wenn Ihr einen Schlaftrunk einnehmt, legt Ihr Euch an die..." */
#define TXT_OBJ_ANWENDUNG_LAEHMUNGSGIFT                                        \
  0x10a6 /* "Ein Stich mit einer kleinen, in das Lähmungsgift getaucht..." */
#define TXT_OBJ_ANWENDUNG_LAEHMUNGSGIFT_SPIELER_ERFOLG                         \
  0x10a7 /* "$N$Z$8FF%1N3$9FF wird sich wundern, warum es alle anderen..." */
#define TXT_OBJ_ANWENDUNG_ANGSTGIFT                                            \
  0x10a8 /* "Ihr solltet das Opfer dieses Giftes ehrlich bedauern. Den..." */
#define TXT_OBJ_ANWENDUNG_ANGSTGIFT_SPIELER_ERFOLG                             \
  0x10a9 /* "$N$Z$8FF%1N3$9FF schreit auf, schlägt wild um sich und lä..." */
#define TXT_OBJ_ANWENDUNG_ANTIDOT                                              \
  0x10aa /* "Ein Antidot macht Euch für eine Runde resistent gegen fol..." */
#define TXT_OBJ_ANWENDUNG_MAGISCHE_TINTE                                       \
  0x10ac /* "Wenn Ihr magische Tinte verwendet, werden für zwei Runden..." */
#define TXT_OBJ_ANWENDUNG_TRUNK_DES_7_SINNS                                    \
  0x10ae /* "Mit diesem mächtigen Trank werdet Ihr herausfinden, welch..." */
#define TXT_H_CMD_WEITER 0x10b0 /* "$C%ia[Weiter]" */
#define TXT_H2_SPENDE_ANSEHEN                                                  \
  0x10b1 /* "$2A$Z$[Ihr dürft spenden$]$N$B%1N3, wollt Ihr für diese >..." */
#define TXT_H2_BETEILIGUNG                                                     \
  0x10b4 /* "$2A$Z$[Beteiligung erwerben$]$N$B%1N3, wollt Ihr für die ..." */
#define TXT_H2_SOELDNER_PLUENDERN                                              \
  0x10b7 /* "$Y$Z$[Plündernde Söldner!$]$N$BWütentende Söldner dringen..." */
#define TXT_H2_SOELDNER_MARODIEREN                                             \
  0x10b8 /* "$Y$Z$[Marodierende Söldner!$]$N$BEinige betrunkene Söldne..." */
#define TXT_H2_BELAGERUNG_START                                                \
  0x10b9 /* "$Y$Z$[Eine Belagerung$]$N$BHerr im Himmel, %s wird von ei..." */
#define TXT_H2_AUFRUHR                                                         \
  0x10bc /* "$Y$Z$[Ein Aufruhr$]$N$BDie Bürgerschaft %ss hat sich auf ..." */
#define TXT_H2_AUFSTAND                                                        \
  0x10be /* "$Y$Z$[Ein Aufstand$]$N$BDie Bürgerschaft %s ist vor das R..." */
#define TXT_H2_FEST                                                            \
  0x10c2 /* "$Y$Z$[Ein Stadtfest$]$N$BDie Stadt %s richtet heuer ein p..." */
#define TXT_H2_FEST_REPLACE                                                    \
  0x10c4 /* ">Feiert und laßt es euch gut gehen - wer weiß, wann wir das ..." */
#define TXT_DUELL_AMT_VERLOREN                                                 \
  0x10c7 /* "$A$Z$[Welch Tragik...$]$N$8FF%1N3$9FF wurde bei einem Due..." */
#define TXT_DUELL_AMT_VERLOREN_REPLACE 0x10c8 /* "er sein" */
#define TXT_DUELL_INTRO_UEBERFLUG_ATHMOTEXTE_FAMILIENGRUFT                     \
  0x10cb /* "$ZUnheimlich liegen die uralten Gräber im Dämmerlicht." */
#define TXT_DUELL_INTRO_BEGRUESSUNG_RUECKEN                                    \
  0x10dd /* "$ZIhr kennt die Regeln, wer dagegen verstößt, dem wird de..." */
#define TXT_DUELL_INTRO_C2_BETRUEGEN                                           \
  0x10de /* "$Z$[Betrügen!$]$N$B%1N1, wollt Ihr versuchen, einen >klei..." */
#define TXT_DUELL_INTRO_C2_SEKUNDANTEN_KOMMENTARE 0x10df /* "$Z>Buuuhhh!<" */
#define TXT_DUELL_INTRO_C3_AUSWAHL                                             \
  0x10e6 /* "$Z$[Runde %i von 3$]$N%1N1, was wollt Ihr in dieser Runde..." */
#define TXT_DUELL_INTRO_C3_AUSWAHL_LAESTERN 0x10e7 /* "$ZIhr lästert:$N" */
#define TXT_DUELL_INTRO_C3_AUSWAHL_LAESTERN_ERFOLG                             \
  0x10f2 /* "$Z%1N1, Ihr seid wütend, Eure Konzentration läßt nach..." */
#define TXT_DUELL_INTRO_C3_AUSWAHL_LAESTERN_MISSERFOLG                         \
  0x10f4 /* "$Z%1N1, Ihr laßt Euch von diesen Worten nicht verwirren..." */
#define TXT_DUELL_INTRO_C3_AUSWAHL_AUSWEICHEN_ERFOLG                           \
  0x10f6 /* "$Z%1N1, es gelingt Euch, eine günstige Haltung einzunehme..." */
#define TXT_DUELL_INTRO_C3_AUSWAHL_AUSWEICHEN_MISSERFOLG                       \
  0x10f8 /* "$Z%1N1, Euer Versuch schlägt fehl, einem möglichen Schuß ..." */
#define TXT_DUELL_INTRO_C3_AUSWAHL_SCHIESSEN                                   \
  0x10fa /* "$Z%1N3: >Jetzt ist es aus!<" */
#define TXT_DUELL_INTRO_C3_AUSWAHL_SCHIESSEN_TREFFER                           \
  0x1102 /* "$Z%1N3: >Arrrgh!<" */
#define TXT_DUELL_INTRO_C3_AUSWAHL_SCHIESSEN_DANEBEN                           \
  0x1109                                 /* "$Z%1N3: >Daneben!<" */
#define TXT_DUELL_INTRO_C3_DOKTOR 0x1113 /* "$Z>Pah, wie spannend!<" */
#define TXT_DUELL_INTRO_C5A                                                    \
  0x111c /* "$Z$[Das Duell ist beendet!$]$N$BEin jeder der beiden Duel..." */
#define TXT_DUELL_INTRO_C5B                                                    \
  0x111d /* "$Z$[Das Duell ist beendet!$]$N$BGetroffen sinkt %1N1 zu B..." */
#define TXT_DUELL_INTRO_D1_HEILEN_JA                                           \
  0x111e /* "$ZDer Doktor heilt einige von %2N3 Wunden..." */
#define TXT_DUELL_INTRO_D1_HEILEN_NICHTS                                       \
  0x111f /* "$ZDer Doktor eilt zu %3N3, doch %1N1 hat keine Verletzung..." */
#define TXT_DUELL_INTRO_D1_BETROGEN_VERWUNDET                                  \
  0x1120 /* "$ZDer Doktor weigert sich wegen %2N3 Betrug, die Wunden z..." */
#define TXT_DUELL_INTRO_D1_BETROGEN_NICHTS                                     \
  0x1121 /* "$Z%1N3 hat zum Glück keine Verletzungen erlitten, denn we..." */
#define TXT_DUELL_INTRO_D2                                                     \
  0x1122 /* "$ZNach dem Duell sind die Differenzen zwischen %3N3 und %..." */
#define TXT_K_ALLGEMEIN_ORGAS 0x1125      /* "Söldner" */
#define TXT_K_ALLGEMEIN_AUSBILDUNG 0x1128 /* "sehr schlecht" */
#define TXT_K_ALLGEMEIN_PAUSE 0x112d      /* "Kampf pausiert..." */
#define TXT_K_B1_EVENT_TRANSPORT                                               \
  0x112e /* "$Z$[Ein Transport rumpelt vorüber...$]$N$BEure Räuber aus..." */
#define TXT_K_B1_EVENT_TRANSPORT_FRAGE                                         \
  0x1133 /* "$BWollt Ihr versuchen, die Waren >%s< davonzutragen?$N%ia..." */
#define TXT_K_B1_EVENT_TRANSPORT_ESKORTE                                       \
  0x1134 /* " In der Sonne glänzt es metallen - eine Eskorte!" */
#define TXT_K_B1_EVENT_TRANSPORT_FREUND 0x1136 /* "Eures Freundes" */
#define TXT_K_B1_EVENT_LOCATION                                                \
  0x1138 /* "$Z$[Auf - zum Angriff!$]$N$BEure %s aus %3E %3G befinden ..." */
#define TXT_K_B1_EVENT_PATROL                                                  \
  0x113b /* "$Z$[Auf - zum Angriff!$]$N$BEure Söldner aus %3E %3G tref..." */
#define TXT_K_B2A                                                              \
  0x113d /* "$Z$[Euer Transport wird überfallen!$]$N$B%E %i %1S rumpel..." */
#define TXT_K_B2A_ESKORTE                                                      \
  0x113e /* "Eure %s ausgebildete Eskorte greift zu den Waffen..." */
#define TXT_K_B2A_EVENT_VERTEIDIGER_FLUCHT_GELINGT                             \
  0x1142 /* "$Z$[Die Flucht gelingt!$]$NEs gelingt Euch zu fliehen. Wu..." */
#define TXT_K_B2A_EVENT_VERTEIDIGER_FLUCHT_MISSLINGT                           \
  0x1143 /* "$Z$[Die Ladung ist zu schwer!$]$N$BOh Graus - Eure Ladung..." */
#define TXT_K_B2A_EVENT_ANGREIFER_FLUCHT_GELINGT                               \
  0x1144 /* "$Z$[Dem Transport gelingt die Flucht!$]$N$BÄrgerlich - di..." */
#define TXT_K_B2A_EVENT_ANGREIFER_FLUCHT_MISSLINGT                             \
  0x1146 /* "$Z$[Ihr stellt den Transport!$]$N$B>Waren her, oder es is..." */
#define TXT_K_B2B_EVENT_ANGREIFER_TARNUNG_NICHT_DURCHSCHAUT                    \
  0x114b /* "$Z$[Wo ist nur der Eingang?$]$N$BSo sehr Eure %s auch suc..." */
#define TXT_K_EINHEITEN 0x1163                 /* "Dolch-Stecher" */
#define TXT_K_C2C_EVENTS_PHASE_2_STIRBT 0x1181 /* "%1N1 stirbt!" */
#define TXT_K_C2C_EVENTS_PHASE_2_WIRD_OHNMAECHTIG                              \
  0x1182 /* "%1N1 wird ohnmächtig!" */
#define TXT_K_C2C_EVENTS_PHASE_2_GIFTDOLCH                                     \
  0x1188 /* "%1s %1N1 ist vergiftet!" */
#define TXT_K_D1_VERTEIDIGER_SIEG                                              \
  0x1189 /* "$Z$[Der Angriff wurde abgeschlagen!$]$N$BHerzlichen Glück..." */
#define TXT_K_D1_VERTEIDIGER_SIEG_TRANSPORT                                    \
  0x118a /* " Der Transport macht sich wieder auf den Weg." */
#define TXT_K_D1_VERTEIDIGER_NIEDERLAGE                                        \
  0x118c /* "$Z$[Ihr habt verloren!$]$N$BEin schwarzer Tag, %1N3! Es i..." */
#define TXT_K_D1_VERTEIDIGER_NIEDERLAGE_TRANSPORT                              \
  0x118d /* " Und dazu wird Euer Transport geplündert!" */
#define TXT_K_D1_ANGREIFER_SIEG                                                \
  0x118e /* "$Z$[Euer Angriff war erfolgreich!$]$N$BHerzlichen Glückwu..." */
#define TXT_K_D1_ANGREIFER_NIEDERLAGE                                          \
  0x118f /* "$Z$[Euer Angriff schlägt fehl!$]$N$BOh je, %1N3! Es ist E..." */
#define TXT_K_D2 0x1191 /* "$Z$[Angreifer und Verteidiger$]$N" */
#define TXT_K_D3 0x1197 /* "$Z$[Gewinne und Verluste$]$N" */
#define TXT_K_D4                                                               \
  0x119f /* "$N$Z$[%1G$]$N$B%1N3, Eure Mannen haben nun die Kontrolle ..." */
#define TXT_K_D4_BESITZ                                                        \
  0x11a0 /* "%ia[Hiermit nehme ich %4b %4s in Besitz!]$A" */
#define TXT_K_D4_RAUBEN 0x11a1 /* "%ia[Lager plündern!]$A" */
#define TXT_K_D4_RANDALE                                                       \
  0x11a2 /* "%ia[Laßt meinen Jungs ihren Spaß - Randale!]$A" */
#define TXT_K_D4_EHRE                                                          \
  0x11a3 /* "%in[Mir genügt die Ehre - zurück zum Stützpunkt!]" */
#define TXT_K_D4_FEEDBACK                                                      \
  0x11a4 /* "$N$Z$8FF%1N3$9FF entschließt sich, %4b %4G sich zu Eigent..." */
#define TXT_K_WEITERE_MELDUNGEN_KEIN_KOPFGELD                                  \
  0x11b6 /* "Leider konntet Ihr kein Kopfgeld einstreichen..." */
#define TXT_K_WEITERE_MELDUNGEN_GIBT_AUF 0x11b7 /* "%1N3 gibt auf!" */
#define TXT_K_WEITERE_MELDUNGEN_EROBERT_FELD                                   \
  0x11b8 /* "%1N3 erobert ein Feld!" */
#define TXT_K_WEITERE_MELDUNGEN_KEINE_MUNITION 0x11b9 /* "Keine Munition!" */
#define TXT_K_WEITERE_MELDUNGEN_KEINE_BOMBEN 0x11ba   /* "Keine Bomben mehr!" */
#define TXT_K_WEITERE_MELDUNGEN_KEINE_GRANATEN                                 \
  0x11bb                                         /* "Keine Granaten mehr!" */
#define TXT_K_WEITERE_MELDUNGEN_NOT_VALID 0x11bc /* "Nicht begehbar..." */
#define TXT_K_WEITERE_MELDUNGEN_AUFGEBEN 0x11bd  /* "Aufgeben" */
#define TXT_CUTSCENES_MB_PACHT                                                 \
  0x11be /* "$Y$Z$[Pachtversteigerung!$]$N$BIhr könnt an der Versteige..." */
#define TXT_CUTSCENES_MB_PACHT_JA_NEIN                                         \
  0x11bf /* "%ia[Ja, ich nehme teil!]$A%in[Nein.]" */
#define TXT_CUTSCENES_MB_PACHT_JA 0x11c0 /* "%ia[Ja, ich nehme teil!]$A" */
#define TXT_CUTSCENES_MB_GEBURT                                                \
  0x11c1 /* "$N$Z$[Nachwuchs!$]$2AIhr bekommt ein Kind - welch freudig..." */
#define TXT_CUTSCENES_MB_GEBURT_DORTHIN                                        \
  0x11c2 /* "$B$2A%ia[Oh, welch' Freude!]$N" */
#define TXT_CUTSCENES_MB_HOCHZEIT_BETEILIGTE                                   \
  0x11c3 /* "$N$Z$[Ihr heiratet!$]$NHeute ist Euer großer Tag, denn$A$..." */
#define TXT_CUTSCENES_MB_HOCHZEIT_OTHER                                        \
  0x11c4 /* "$N$Z$[Eine Hochzeit!$]$NHeuer schließen $8FF%1N3$9FF und ..." */
#define TXT_CUTSCENES_MB_HINRICHTUNG_OPFER                                     \
  0x11c5 /* "$N$Z$[Euer letztes Stündlein!$]$2AHoffentlich habt Ihr Eu..." */
#define TXT_CUTSCENES_MB_HINRICHTUNG_HISTORIE                                  \
  0x11c8 /* "$Z$[Eine Hinrichtung!$]$A$BHeuer wird auf dem Richtplatz ..." */
#define TXT_CUTSCENES_MB_HINRICHTUNG_DORTHIN                                   \
  0x11c9 /* "$B$2A%ia[Weiter!!!]$N" */
#define TXT_CUTSCENES_MB_DUELL_BETEILIGTE                                      \
  0x11ca /* "$A$Z$[Duell!$]$NIhr habt Euch mit$A$8FF%3N3$9FF$Azum Duel..." */
#define TXT_CUTSCENES_MB_DUELL_DORTHIN                                         \
  0x11cd /* "%ia[Ich mache kurzen Prozeß!]" */
#define TXT_CUTSCENES_MB_DUELL_SCHON_TOT                                       \
  0x11ce /* "$A$Z$[Das Duell findet nicht statt!$]$NDa einer der Duell..." */
#define TXT_CUTSCENES_MB_DUELL_VERHINDERT                                      \
  0x11cf /* "$A$Z$[Das Duell findet nicht statt!$]$NDa einer der Duell..." */
#define TXT_CUTSCENES_MB_PROZESS_OK_ANKLAEGER                                  \
  0x11d0 /* "$N$Z$[Euer Prozeßtermin!$]$NIhr habt einen angenehmen Ter..." */
#define TXT_CUTSCENES_MB_PROZESS_OK_ANGEKLAGTER                                \
  0x11d1 /* "$N$Z$[Verhandlung gegen Euch!$]$N$8FF%1N3$9FF hat Euch >v..." */
#define TXT_CUTSCENES_MB_PROZESS_OK_RICHTER                                    \
  0x11d2 /* "$N$Z$[Gerichtstermin als Richter!$]$NEuch obliegt es, heu..." */
#define TXT_CUTSCENES_MB_PROZESS_OK_BEISITZER                                  \
  0x11d3 /* "$N$Z$[Gerichtstermin als Beisitzer!$]$NIm Fall $8FF%1N3$9..." */
#define TXT_CUTSCENES_MB_PROZESS_OK_FOLTERKNECHT                               \
  0x11d5 /* "$N$Z$[Gerichtstermin als Folterknecht!$]$NEuch obliegt es..." */
#define TXT_CUTSCENES_MB_PROZESS_OK_DORTHIN                                    \
  0x11d7 /* "$2A%ia[Ja, zum Gericht!]$N" */
#define TXT_CUTSCENES_MB_PROZESS_CANCEL_ANKLAEGER                              \
  0x11d8 /* "$N$Z$[Gerichtstermin!$]$N$ZEuer Termin fällt aus, da der ..." */
#define TXT_CUTSCENES_MB_PROZESS_CANCEL_ANGEKLAGTER                            \
  0x11d9 /* "$N$Z$[Gerichtstermin!$]$N$ZEuer Termin fällt aus, da der ..." */
#define TXT_CUTSCENES_MB_PROZESS_CANCEL_RICHTER                                \
  0x11da /* "$N$Z$[Gerichtstermin!$]$N$ZEuer Termin fällt aus, da der ..." */
#define TXT_CUTSCENES_MB_PROZESS_CANCEL_BEISITZER                              \
  0x11db /* "$N$Z$[Gerichtstermin!$]$N$ZEuer Termin fällt aus, da eine..." */
#define TXT_CUTSCENES_MB_PROZESS_CANCEL_FOLTERKNECHT                           \
  0x11dc /* "$N$Z$[Gerichtstermin!$]$N$ZEuer Termin fällt aus, da der ..." */
#define TXT_CUTSCENES_MB_PROZESS_CANCELJAIL                                    \
  0x11de /* "$Z$[Gerichtstermin$]$2A$8FF%1N3$9FF verbringt einen länge..." */
#define TXT_CUTSCENES_MB_PROZESS_CANCELCAPTURED                                \
  0x11df /* "$Z$[Gerichtstermin$]$2A$8FF%1N3$9FF ist seltsamerweise un..." */
#define TXT_CUTSCENES_MB_KAMPF_TRANSPORT_TAETER                                \
  0x11e0 /* "$N$Z$[Raubüberfall!$]$NEure gemeinen Räuber haben einen v..." */
#define TXT_CUTSCENES_MB_KAMPF_TRANSPORT_OPFER                                 \
  0x11e1 /* "$N$Z$[Überfall!$]$NEiner Eurer Transporte wird von $8FF%2..." */
#define TXT_CUTSCENES_MB_KAMPF_TRANSPORT_DORTHIN                               \
  0x11e2 /* "$2A%ia[Ja, auf in den Kampf!]$N" */
#define TXT_CUTSCENES_MB_KAMPF_GEBAEUDE_TAETER                                 \
  0x11e3 /* "$N$Z$[Stürmt die Mauern!$]$NEure mutigen %1S stehen vor d..." */
#define TXT_CUTSCENES_MB_KAMPF_GEBAEUDE_OPFER                                  \
  0x11e4 /* "$N$Z$[Ein heimtückischer Angriff!$]$N$8FF%2N3$9FF arglist..." */
#define TXT_CUTSCENES_MB_KAMPF_GEBAEUDE_DORTHIN                                \
  0x11e5 /* "$2A%ia[Ja, metzeln...]$N" */
#define TXT_CUTSCENES_MB_KAMPF_PATROL_TAETER                                   \
  0x11e6 /* "$N$Z$[Nieder mit dem Räuberpack!$]$NEine Eurer Söldner-Pa..." */
#define TXT_CUTSCENES_MB_KAMPF_PATROL_OPFER                                    \
  0x11e7 /* "$N$Z$[Oh je - eine Patrouille!$]$N$8FF%2N3$9FF Söldner ha..." */
#define TXT_CUTSCENES_MB_KAMPF_PATROL_DORTHIN                                  \
  0x11e8 /* "$2A%ia[Ja, zückt die Schwerter!]$N" */
#define TXT_EINWOHNERKOMMENTARE_TAETIGKEIT_ANGRIFF_GEBAEUDE                    \
  0x124a /* "Wir werden diesem feigen Pack in %2N3 %3G gewaltig einhei..." */
#define TXT_EINWOHNERKOMMENTARE_TAETIGKEIT_BAUM_FAELLEN                        \
  0x124d /* "Dumdidum... Ich bin Holzfäller und mir geht's gut..." */
#define TXT_EINWOHNERKOMMENTARE_TAETIGKEIT_EINBRUCH                            \
  0x1250 /* "Wenn ein paar Münzen in %2N3 %3G fehlen, wird's schon nic..." */
#define TXT_EINWOHNERKOMMENTARE_TAETIGKEIT_ENTFUEHRUNG                         \
  0x1253 /* "Bald wird %1N3 sicher und unbemerkt in unserem Versteck s..." */
#define TXT_EINWOHNERKOMMENTARE_TAETIGKEIT_KRAEUTERSUCHE                       \
  0x1256 /* "Ich kenn' da ein Plätzchen im Wald, auf dem die besten Kr..." */
#define TXT_EINWOHNERKOMMENTARE_TAETIGKEIT_RAZZIA                              \
  0x1259 /* "Nun ist's aus mit dem Gaunerpack in %2N3 %3G - hehe!" */
#define TXT_EINWOHNERKOMMENTARE_TAETIGKEIT_SABOTAGE                            \
  0x125c /* "Hihi, das wird ein Spaß, wenn %2N3 %3G gleich in Rauch au..." */
#define TXT_EINWOHNERKOMMENTARE_TAETIGKEIT_SCHUTZGELD                          \
  0x125f /* "Keine Angst: Wir brechen höchstens ein paar Knochen - hehe!" */
#define TXT_EINWOHNERKOMMENTARE_TAETIGKEIT_SPIONAGE                            \
  0x1262 /* "Bitte nicht so viel Aufsehen! Ich beobachte nämlich %1N3..." */
#define TXT_EINWOHNERKOMMENTARE_TAETIGKEIT_SPIONAGE_GEBAEUDE                   \
  0x1265 /* "Ein genauer Lageplan aller Fallen in %2N3 %3G wird sehr n..." */
#define TXT_EINWOHNERKOMMENTARE_TAETIGKEIT_STREIFENGANG                        \
  0x1268 /* "Haltet mich bitte nicht von der Arbeit ab, ich beschütze ..." */
#define TXT_EINWOHNERKOMMENTARE_TAETIGKEIT_TASCHENDIEBSTAHL                    \
  0x126b /* "Hihi... ich krall' mir heut' 'nen fetten Beutel..." */
#define TXT_EINWOHNERKOMMENTARE_TAETIGKEIT_UEBERFALL_TRANSPORT                 \
  0x126e /* "Psst... ich hör' da 'nen Karren kommen!" */
#define TXT_EINWOHNERKOMMENTARE_TAETIGKEIT_UEBERPRUEFUNG                       \
  0x1271 /* "So, nun nehmen wir mal %2N3 %1G genau unter die Lupe." */
#define TXT_EINWOHNERKOMMENTARE_TAETIGKEIT_UMLANDSPATROUILLE                   \
  0x1274 /* "Halt! Wer da?!" */
#define TXT_EINWOHNERKOMMENTARE_TAETIGKEIT_VERPRUEGELN                         \
  0x1277 /* "Hehe - heute bekommt %1N3 eine Tracht Prügel!" */
#define TXT_EINWOHNERKOMMENTARE_TAETIGKEIT_ALTERN_LASSEN                       \
  0x127a /* "Bitte geht mir aus dem Weg - ich muß %4N3 berühren!" */
#define TXT_EINWOHNERKOMMENTARE_TAETIGKEIT_VERSICHERUNG                        \
  0x127d /* "Möchtet Ihr vielleicht einen Pakt mit dem Tod eingehen?" */
#define TXT_EINWOHNERKOMMENTARE_TAETIGKEIT_BETTELN                             \
  0x1280 /* "Eine milde Gabe im Namen der Nächstenliebe, bitte..." */
#define TXT_EINWOHNERKOMMENTARE_TAETIGKEIT_SUCHEN_KNOCHEN                      \
  0x1283 /* "Hrrg... ich suche gerade nach Knochen..." */
#define TXT_EINWOHNERKOMMENTARE_TAETIGKEIT_SUCHEN_SCHNEIDER                    \
  0x1286 /* "Der Meister braucht noch Rohstoffe für die neue Kollektion." */
#define TXT_EINWOHNERKOMMENTARE_TAETIGKEIT_SUCHEN_ZIGEUNER                     \
  0x1289 /* "Jetzt habt Ihr beinahe den Hasen verscheucht!" */
#define TXT_KAMMER_PRAEP_DATIV 0x12a9     /* "In den" */
#define TXT_KAMMER_NAME_NOMINATIV 0x12b2  /* "Dynastien" */
#define TXT_KAMMER_NAME_DATIV 0x12bb /* "Dynastien" */
#define TXT_ABSETZUNG_UEBERSCHRIFT 0x12c4 /* "$Z$[Absetzung$]$N" */
#define TXT_ABSETZUNG_INTRO                                                    \
  0x12c5 /* "$Z%s %s hat %1N3 die Absetzung von %3N3 beantragt...$A" */
#define TXT_ABSETZUNG_ABSTIMMEN_SPIELER                                        \
  0x12c6 /* "$A$Z%1N3 soll abgesetzt werden.$AWie wollt Ihr Euch als %..." */
#define TXT_ABSETZUNG_ABSTIMMEN_NPC 0x12c7    /* "$Z%1N3 sagt..." */
#define TXT_ABSETZUNG_ABSTIMMEN_NPC_JA 0x12c8 /* "$N$Z>Absetzen!<" */
#define TXT_ABSETZUNG_ABSTIMMEN_NPC_ENTHALTUNG                                 \
  0x12c9 /* "$N$Z>Ich enthalte mich.<" */
#define TXT_ABSETZUNG_ABSTIMMEN_NPC_NEIN                                       \
  0x12ca /* "$N$Z>Ich bin gegen die Absetzung!<" */
#define TXT_ABSETZUNG_ABSTIMMEN_NPC_KOMMENTARE_GUNST_PRO                       \
  0x12cb /* "$NSchließlich schätze ich %4N3." */
#define TXT_ABSETZUNG_ABSTIMMEN_NPC_KOMMENTARE_GUNST_CONTRA                    \
  0x12cd /* "$NIch schätze %4N3 mehr als %4N3." */
#define TXT_ABSETZUNG_ABSTIMMEN_NPC_KOMMENTARE_RHETORIK_PRO                    \
  0x12cf /* "$N%2N3 Argumente haben mich überzeugt." */
#define TXT_ABSETZUNG_ABSTIMMEN_NPC_KOMMENTARE_RHETORIK_CONTRA                 \
  0x12d1 /* "$N%2N3 Verteidigung war sehr überzeugend." */
#define TXT_ABSETZUNG_ABSTIMMEN_STATUS 0x12d3 /* "Absetzen" */
#define TXT_ABSETZUNG_ABSTIMMEN_ERGEBNIS_ABGESETZT                             \
  0x12d6 /* "$ZMit %i zu %i Stimmen wird %1N3 des Amtes enthoben!" */
#define TXT_ABSETZUNG_ABSTIMMEN_ERGEBNIS_NEIN                                  \
  0x12d7 /* "$ZDie Abstimmung endet mit %i zu %i Stimmen. Damit bleibt..." */
#define TXT_AMTSWAHL_UEBERSCHRIFT 0x12d8 /* "$Z$[Amtswahl$]$N" */
#define TXT_AMTSWAHL_INTRO                                                     \
  0x12d9 /* "$Z%s %s wird nun das Amt des %2s besetzt. Es gibt folgen..." */
#define TXT_AMTSWAHL_LISTE_NPCENTSCHEID 0x12db /* "$A$L%1N2, %1N5" */
#define TXT_AMTSWAHL_ABSTIMMEN_SPIELER_EINZIGER_ERNENNER                       \
  0x12dc /* "$Z%1N2,! als %1N5 könnt Ihr das Amt des >%2s< besetzen. F..." */
#define TXT_AMTSWAHL_ABSTIMMEN_SPIELER_MEHRERE_ERNENNER                        \
  0x12dd /* "$Z%1N2,! als %1N5 habt Ihr eine Stimme bei der Wahl des n..." */
#define TXT_AMTSWAHL_ABSTIMMEN_NPC 0x12de /* "$Z%1N3 entscheidet sich für..." */
#define TXT_AMTSWAHL_ERGEBNIS_NUR_EIN_BEWERBER                                 \
  0x12e0 /* "$ZMangels weiterer Bewerber wird %1N2 %s..." */
#define TXT_AMTSWAHL_ERGEBNIS_KEINE_ERNENNER_VORHANDEN                         \
  0x12e1 /* "$ZIn Ermangelung eines Ernenners entscheidet das Los für..." */
#define TXT_AMTSWAHL_ERGEBNIS_PATT                                             \
  0x12e3 /* "$C$ZPatt! Das Los entscheidet für..." */
#define TXT_AMTSWAHL_ERGEBNIS_MEHRHEIT                                         \
  0x12e5 /* "$ZDamit geht das %s-Amt an %4N2!" */
#define TXT_ZF_PERS_GELDPLUS_STEUERPLUS                                        \
  0x12e7 /* "$Z$ADas Glück ist mit Euch!$NDer Stadtrat hat beschlossen..." */
#define TXT_DYNASTY_PEACE                                                      \
  0x132f /* "$Y$Z$[Ein Friedensangebot$]$N$B$8FF%1N3$9FF grüßt Euch fr..." */
#define TXT_DYNASTY_PEACE_MALE 0x1330   /* "Verehrtester" */
#define TXT_DYNASTY_PEACE_FEMALE 0x1333 /* "Verehrteste" */
#define TXT_DYNASTY_PEACE_TEXT                                                 \
  0x1336 /* "Ist es nicht der harte Konkurrenzkampf, der so viele Handels..." */
#define TXT_DYNASTY_WARNING                                                    \
  0x1339 /* "$Y$Z$[Eine Warnung$]$N$B$8FF%1N3$9FF ermahnt Euch mit ern..." */
#define TXT_DYNASTY_WARNING_MALE 0x133a   /* "Werter" */
#define TXT_DYNASTY_WARNING_FEMALE 0x133d /* "Werte" */
#define TXT_DYNASTY_WARNING_TEXT                                               \
  0x1340 /* "ich warne Euch: Kommt dem Hause %1N6 nicht in die Quere, ..." */
#define TXT_DYNASTY_WAR                                                        \
  0x1343 /* "$Y$Z$[Familienfehde$]$N$B$8FF%1N3$9FF erklärt Euch die Fe..." */
#define TXT_DYNASTY_WAR_MALE 0x1344   /* "Verachtenswerter" */
#define TXT_DYNASTY_WAR_FEMALE 0x1347 /* "Verachtenswerte" */
#define TXT_DYNASTY_WAR_TEXT                                                   \
  0x134a /* "Nun heißt es: Auge um Auge, Zahn um Zahn! Das Haus %1N6 w..." */
#define TXT_TAGESORDNUNG_TITEL 0x139c    /* "$Z$[Tagesordnung einsehen$]" */
#define TXT_TAGESORDNUNG_NOTHING 0x139d  /* "$NKeine" */
#define TXT_TAGESORDNUNG_ABSETZEN 0x139e /* "$ZAbsetzungsanträge" */
#define TXT_TAGESORDNUNG_ERNENNEN 0x13a0 /* "$ZErnennungen" */
#define TXT_TAGESORDNUNG_ADDON 0x13a2    /* "$ZMinisterwahl" */
#define TXT_AMTLISTMSG 0x13ac /* "$Z$[Für Euch zugängliche Ämter$]$N" */
#define TXT_ANTRAEGE_METHODEN_PROZENT                                          \
  0x13d0 /* "$BWollt Ihr eine Änderung des Gesetzes über %b >%4s< durc..." */
#define TXT_ANTRAEGE_METHODEN_PROZENT_INFINITIV 0x13d3 /* "festlegen" */
#define TXT_ANTRAEGE_METHODEN_NIVEAU                                           \
  0x13da /* "$BWollt Ihr eine Änderung des Gesetzes über %b >%4s< durc..." */
#define TXT_ANTRAEGE_METHODEN_NIVEAU_PARAS 0x13dd /* "sehr hoch" */
#define TXT_ANTRAEGE_METHODEN_JANEIN                                           \
  0x13e3 /* "$BWollt Ihr eine Änderung des Gesetzes über %b >%4s< durc..." */
#define TXT_ANTRAEGE_METHODEN_JANEIN_PARAS 0x13e6 /* "erlaubt" */
#define TXT_ANTRAEGE_METHODEN_GLAUBEN                                          \
  0x13e9 /* "$BWollt Ihr beantragen, daß der Glauben der Stadt fortan ..." */
#define TXT_ANTRAEGE_METHODEN_GLAUBEN_PARAS 0x13ec /* "katholisch" */
#define TXT_STADTGESETZE_INFOZEILE 0x13f3          /* "Verfassungs-Gesetze" */
#define TXT_STADTGESETZE_UEBERSCHRIFT 0x13f6 /* "$ZDie Stadtverfassung$N$B" */
#define TXT_STADTGESETZE_EVANG_KATHOL 0x13f9 /* "katholischen" */
#define TXT_STADTGESETZE_EVANG_KATHOL_1517 0x13fb /* "katholischen" */
#define TXT_STADTGESETZE_RECHTSPRECHUNG_HAERTE_NAME                            \
  0x13fd /* "Härte der Rechtsprechung" */
#define TXT_STADTGESETZE_STADTGLAUBEN_VORWURF                                  \
  0x140a /* "Ihr Ketzer! Ihr hattet mehrfach nicht den vorgeschriebene..." */
#define TXT_STADTGESETZE_BUECHER_UND_PAMPHLETE_VORWURF                         \
  0x140f /* "Es reicht! Mehrfach habt Ihr lästerliche Schriften verbre..." */
#define TXT_STADTGESETZE_BELEIDIGUNG_VORWURF                                   \
  0x1414 /* "Es reicht! Eure wiederholten Beleidigungen gegen ehrbare ..." */
#define TXT_STADTGESETZE_KANONENTURM_VORWURF                                   \
  0x1428 /* "Ihr seid eine Gefahr für die Stadt! Das Gericht muß für d..." */
#define TXT_STADTGESETZE_UMSATZSTEUER_NAME 0x142a /* "Umsatzsteuer" */
#define TXT_STADTGESETZE_WUCHERZINSSATZ_VORWURF                                \
  0x1446 /* "Ihr Wucherer! Ihr habt vielfach zu hohe Zinsen genommen. ..." */
#define TXT_STADTGESETZE_BESTECHUNG_VORWURF                                    \
  0x1450 /* "Ihr habt Euch andere wiederholt durch Bestechungen gefügi..." */
#define TXT_STADTGESETZE_PARFUMS_NAME 0x1452 /* "Verwendung von Parfum" */
#define TXT_STADTGESETZE_PARFUMS_VORWURF                                       \
  0x1455 /* "Ihr habt mehrfach Parfums verwendet - das ist illegal!$N" */
#define TXT_STADTGESETZE_TRAENKE_VORWURF                                       \
  0x145a /* "Ihr habt mehrfach Tränke benutzt - wollt Ihr, daß der Inq..." */
#define TXT_STADTGESETZE_DROHUNG_VORWURF                                       \
  0x145f /* "Es scheint eine Lust von Euch zu sein, andere durch Drohu..." */
#define TXT_STADTGESETZE_DUELL_VORWURF                                         \
  0x1464 /* "Glaubt Ihr wirklich, mit Duellen Eure Probleme lösen zu k..." */
#define TXT_STADTGESETZE_VERPRUEGELN_VORWURF                                   \
  0x1469 /* "Schläger! Ihr habt mehrfach unbescholtene Bürger verprüge..." */
#define TXT_STADTGESETZE_ERPRESSUNG_VORWURF                                    \
  0x146e /* "Mit Euren schändlichen Erpressungen muß endlich Schluß se..." */
#define TXT_STADTGESETZE_DIEBSTAHL_VORWURF                                     \
  0x1473 /* "Für Eure ewigen Diebstähle gehören Euch die Hände abgesch..." */
#define TXT_STADTGESETZE_SABOTAGE_VORWURF                                      \
  0x1478 /* "Mit Euren Sabotageakten muß endlich Schluß sein. Übergebt..." */
#define TXT_STADTGESETZE_RAEUBERTUM_VORWURF                                    \
  0x147d /* "Mit Euren finst'ren Räuberhorden habt Ihr mehrfach Transp..." */
#define TXT_STADTGESETZE_ENTFUEHRUNG_VORWURF                                   \
  0x1482 /* "Wiederholt habt Ihr unschuldige Bürger entführt und gefan..." */
#define TXT_STADTGESETZE_NEKROMANTIE_VORWURF                                   \
  0x1487 /* "Ihr seid ein Teufel! Ihr habt wiederholt reine Seelen ins..." */
#define TXT_STADTGESETZE_HEXEREI_VORWURF                                       \
  0x148c /* "Ihr habt wiederholt teuflische Flüche bewirken lassen - d..." */
#define TXT_PROZESS_1                                                          \
  0x148e /* "$Z>Keine Aufregung, Leute! Alle Beweise bleiben erhalten!..." */
#define TXT_PROZESS_2 0x1499 /* "$Z>%1N3! Ich werfe Euch folgendes vor:<" */
#define TXT_PROZESS_3                                                          \
  0x14ba /* "$Z>%1N3, Ihr seid %i Verbrechen beschuldigt, was habt Ihr..." */
#define TXT_PROZESS_3_SCHULDIG 0x14be   /* "Ich bin schuldig!" */
#define TXT_PROZESS_3_UNSCHULDIG 0x14c4 /* "Ich bin unschuldig!" */
#define TXT_PROZESS_4                                                          \
  0x14ca /* "$Z>%1N3, wegen der Schwere Eurer Vorwürfe gegen %4N3 könn..." */
#define TXT_PROZESS_4_NO                                                       \
  0x14d8 /* "$Z>Ich verzichte auf die Peinliche Befragung!<" */
#define TXT_PROZESS_4_YES 0x14d9 /* "$Z>Ja, auf in die Folterkammer!<" */
#define TXT_PROZESS_5 0x14da     /* "$Z>Ich wähle %b %4s!" */
#define TXT_PROZESS_5_FOLTER0                                                  \
  0x14e1 /* "$Z%1N3 flüstert %3N3 zu: >Ich helfe Euch...<" */
#define TXT_PROZESS_5_FOLTER1                                                  \
  0x14e4 /* "$Z>So sei es! Kerkermeister, hier ist Euer Geld. Waltet E..." */
#define TXT_PROZESS_5_FOLTER2_UNSCHULDSBETEUERUNG                              \
  0x14e6 /* "$ZSo glaubt mir doch, ich war's nicht..." */
#define TXT_PROZESS_5_FOLTER2_KOMMANDOS 0x14ec /* "$Z>%s<" */
#define TXT_PROZESS_5_FOLTER2_WEITER                                           \
  0x1510 /* "$Z>Haltet ein... Ich gestehe!<" */
#define TXT_PROZESS_5_FOLTER2_WEITER_OPFER_SPRUCH                              \
  0x1514 /* "Und eine schwarze Katze besitze ich auch..." */
#define TXT_PROZESS_5_FOLTER3                                                  \
  0x151e /* "$Z>Ich halte fest, %1N3 hat gestanden. Hm, %1N3, jetzt ha..." */
#define TXT_PROZESS_6_FOLTERERGEBNIS                                           \
  0x1520 /* "$Z>Die Peinliche Befragung von %3N3 hat %s!<" */
#define TXT_PROZESS_6_ANKUENDIGUNG                                             \
  0x1523 /* "$Z>Kommen wir nun zur Urteilsfindung...<" */
#define TXT_PROZESS_6_ABSTIMMUNG_NICHTSPIELER                                  \
  0x1528 /* "$Z%1N3 plädiert auf..." */
#define TXT_PROZESS_6_ABSTIMMUNG_SPIELER                                       \
  0x1529 /* "$B%1N3, wofür plädiert Ihr?$N" */
#define TXT_PROZESS_6_ABSTIMMUNG_ERGEBNISSE 0x152c /* "$Z>Schuldig!<" */
#define TXT_PROZESS_7_NICHT_SCHULDIG                                           \
  0x152e                              /* "$Z>Damit ist %1N3 freigesprochen!<" */
#define TXT_PROZESS_7_SCHULDIG 0x152f /* "$Z>Damit ist %1N3 überführt!<$N" */
#define TXT_PROZESS_7_STRAFEN 0x1534  /* "Pranger!" */
#define TXT_PROZESS_7_STRAFEN_HINRICHTUNGSART 0x1552 /* "durch Köpfen" */
#define TXT_PROZESS_8                                                          \
  0x1557 /* "$Z>Die Gerichtskosten von %T trägt %1N3! Damit ist die Ve..." */
#define TXT_BERUF_STUFE 0x1558 /* "Ehre bereitet." */
#define TXT_BERUF_BERUFSKLASSEN 0x158a /* "" */
#define TXT_BERUF_ANNOUNCE                                                     \
  0x159a /* "$Z$[Neuen Meistergrad erlangen$]$2A$B%1N3, Ihr habt unser..." */
#define TXT_BERUF_TRAINING_UEBERSCHRIFT                                        \
  0x15bb /* "$Z$[Neuen Meistergrad erlangen$]$2A" */
#define TXT_BERUF_TRAINING_WARTEN                                              \
  0x15bc /* "$3A$B%1N3, Ihr werdet im %D die Möglichkeit erhalten, mit..." */
#define TXT_BERUF_TRAINING_IM_TRAINING                                         \
  0x15bd /* "$3A$B%1N3, Ihr seid gerade mit dem Studium für den >%1s<-..." */
#define TXT_BERUF_TRAINING_MAXIMUM                                             \
  0x15be /* "$3A$B%1N3, Ihr habt unserem Berufsstand zur höchsten Ehre..." */
#define TXT_BERUF_TRAINING_MENUE                                               \
  0x15bf /* "$3A$B%1N3, Ihr könnt nunmehr für %a das Studium für den >..." */
#define TXT_BERUF_URKUNDE                                                      \
  0x15c3 /* "$Y$R%s, %D$N$ZHerzlichen Glückwunsch!$N$BEure Anstrengung..." */
#define TXT_BERUF_BONUS_AP                                                     \
  0x15c5 /* "Bonus $a für Euren 6. Meistergrad als %s" */
#define TXT_VERLEIHUNG_TITEL_ERHALTEN                                          \
  0x1617 /* "$Y$R%s, im %D$N$ZDer kaiserliche Herold verkündet:$2A$B>I..." */
#define TXT_VERLEIHUNG_TITEL_FB                                                \
  0x161a /* "$A$Z$[Ein Titel wurde vergeben!$]$NDer Kaiser hat einem E..." */
#define TXT_VERLEIHUNG_TITEL_CMD 0x161c /* "$Z%ia[Weiter]" */
#define TXT_VERLEIHUNG_TITEL_BUERGERRECHT_KAUFEN                               \
  0x161d /* "$Z$[Bürgerrecht$]$N%1N3, Ihr seid ein angesehenes Mitglie..." */
#define TXT_GESUNDHEIT_KRANKHEITEN_PEST 0x161e /* "Pest" */
#define TXT_GESUNDHEIT_KRANKHEITEN_RUHR 0x161f /* "Ruhr" */
#define TXT_GESUNDHEIT_KRANKHEITEN_LUNGENENTZUENDUNG                           \
  0x1620                                              /* "Lungenentzündung" */
#define TXT_GESUNDHEIT_KRANKHEITEN_HUSTEN 0x1621      /* "Husten" */
#define TXT_GESUNDHEIT_KRANKHEITEN_HAARAUSFALL 0x1622 /* "Haarausfall" */
#define TXT_GESUNDHEIT_KRANKHEITEN_ANGST_IM_DUNKELN                            \
  0x1623 /* "Angst im Dunkeln" */
#define TXT_GESUNDHEIT_KRANKHEITEN_VERGESSLICHKEIT                             \
  0x1624                                               /* "Vergesslichkeit" */
#define TXT_GESUNDHEIT_KRANKHEITEN_LACHANFAELLE 0x1625 /* "Lachanfall" */
#define TXT_GESUNDHEIT_KRANKHEITEN_KNOCHENBRUCH 0x1626 /* "Knochenbruch" */
#define TXT_NEV_ARBEITER_KRANK                                                 \
  0x1630 /* "$A$ZEin Arbeiter ist erkrankt!$N%1N4 aus %E %3G %s, arbei..." */
#define TXT_NEV_ARBEITER_KRANK_GEHT                                            \
  0x1631 /* "$A$ZEin Arbeiter ist schwer erkrankt!$N%1N4 aus %E %3G %s..." */
#define TXT_NEV_ARBEITER_KRANK_TOD                                             \
  0x1632 /* "$A$ZEin Arbeiter stirbt!$N%1N4 aus %E %3G ist heuer an ei..." */
#define TXT_NEV_SPIELER_KRANK                                                  \
  0x163c /* "$N$Z$[Ihr seid erkrankt!$]$NGott helfe Euch, denn %s.$AÜb..." */
#define TXT_ZM_PREIS_INFOZEILE 0x1641    /* "Warenpreise manipulieren!" */
#define TXT_ZM_PREIS_UEBERSCHRIFT 0x1643 /* "$Z$[Warenpreise manipulieren!$]" */
#define TXT_ZM_PREIS_MENUE                                                     \
  0x1644 /* "$BAls %s könnt Ihr für %a die Preise von 2 zufälligen %sP..."; +1: the raise button of ai_GuildLevel1Window; +2: the lower button of ai_GuildLevel1Window; +3: the close button of ai_GuildLevel1Window */
#define TXT_ZM_PREIS_BERUFSGRUPPEN 0x1648 /* "" */
#define TXT_ZM_PREIS_MB_ERHOEHUNG                                              \
  0x1655 /* "$Z$[Warenpreise steigen!$]$2A$BEin Gerücht verbreitet sic..." */
#define TXT_ZM_PREIS_MB_ERHOEHUNG_GERUECHT                                     \
  0x1656 /* "Angeblich ist es in unseren Nachbarstädten zu diversen Un..." */
#define TXT_ZM_PREIS_MB_PREISVERFALL                                           \
  0x1659 /* "$Z$[Warenpreise sinken!$]$2A$BDie Nachricht ist schon in ..." */
#define TXT_ZM_PREIS_MB_PREISVERFALL_GERUECHT                                  \
  0x165a /* "Angeblich ist es den %sBetrieben in einer benachbarten St..." */
#define TXT_ZM_AUFWIEGELN_INFOZEILE 0x165d /* "Arbeiter aufwiegeln!" */
#define TXT_ZM_AUFWIEGELN_UEBERSCHRIFT                                         \
  0x165f /* "$Z$[Arbeiter aufwiegeln!$]"; the map-pick prompt of ai_GuildGiftEntry and the head of its callback's window */
#define TXT_ZM_AUFWIEGELN_MENUE                                                \
  0x1660 /* "$BWollt Ihr als %s für %a und %T die Arbeiter in $8FF%2N3..." */
#define TXT_ZM_AUFWIEGELN_MB_TAETER                                            \
  0x1661 /* "$Z$[Arbeiter werden aufgewiegelt!$]$2A$BIhr verbreitet ei..." */
#define TXT_ZM_AUFWIEGELN_MB_NEUTRAL                                           \
  0x1662 /* "$Z$[Arbeiter werden aufgewiegelt!$]$2A$BIrgend jemand muß..." */
#define TXT_ZM_AUFWIEGELN_MB_OPFER                                             \
  0x1663 /* "$Z$[Arbeiter werden aufgewiegelt!$]$2A$BOh je! Irgend jem..." */
#define TXT_ZM_POLITIK_POLITIK 0x1664 /* "bei den Stadtdienern" */
#define TXT_ZM_POLITIK_SCHMIED_UND_TISCHLER_INFOZEILE                          \
  0x166a /* "Zwist in einer Kammer sähen!" */
#define TXT_ZM_POLITIK_SCHMIED_UND_TISCHLER_UEBERSCHRIFT                       \
  0x166c /* "$Z$[Zwist in einer Kammer sähen!$]"; the column menu prompt of ai_GuildLevel3Entry for the second offices 0x1f / 0x21 */
#define TXT_ZM_POLITIK_SCHMIED_UND_TISCHLER_MENUE                              \
  0x166d /* "$BWollt Ihr als %s für %a versuchen, Unfrieden und Mißtra..." */
#define TXT_ZM_POLITIK_SCHMIED_UND_TISCHLER_MB_TAETER_FUNKTIONIERT             \
  0x166e /* "$Z$[Ihr säht Zwist im Rathaus!$]$2A$BIhr sorgt vermittels..." */
#define TXT_ZM_POLITIK_SCHMIED_UND_TISCHLER_MB_TAETER_FEHLSCHLAG               \
  0x166f /* "$Z$[Euer Versuch scheitert kläglich!$]$2A$BEuer Versuch, ..." */
#define TXT_ZM_POLITIK_SCHMIED_UND_TISCHLER_MB_NEUTRAL_FUNKTIONIERT            \
  0x1670 /* "$Z$[Jemand säht Zwist im Rathaus!$]$2A$BJemand verbreitet..." */
#define TXT_ZM_POLITIK_SCHMIED_UND_TISCHLER_MB_NEUTRAL_FEHLSCHLAG              \
  0x1671 /* "$Z$[Eine Intrige ist gescheitert!$]$2A$BDer Versuch von j..." */
#define TXT_ZM_POLITIK_SCHMIED_UND_TISCHLER_MB_OPFER_FUNKTIONIERT              \
  0x1672 /* "$Z$[Gegen Euch wurde intrigiert!$]$2A$BJemand hat >üble A..." */
#define TXT_ZM_POLITIK_SCHMIED_UND_TISCHLER_MB_OPFER_FEHLSCHLAG                \
  0x1673 /* "$Z$[Eine Intrige wurde aufgedeckt!$]$2A$BDer Versuch von ..." */
#define TXT_ZM_POLITIK_STEINMETZ_INFOZEILE 0x1674 /* "Bewunderung erzeugen!" */
#define TXT_ZM_POLITIK_STEINMETZ_UEBERSCHRIFT                                  \
  0x1676 /* "$Z$[Bewunderung erzeugen!$]"; the column menu prompt of ai_GuildLevel3Entry for the second office 0x20 */
#define TXT_ZM_POLITIK_STEINMETZ_MENUE                                         \
  0x1677 /* "$BWollt Ihr als %s für %a versuchen, eine wunderschöne St..." */
#define TXT_ZM_POLITIK_STEINMETZ_MB_TAETER_FUNKTIONIERT                        \
  0x1678 /* "$Z$[Ihr werdet bewundert!$]$2A$BEure Statue sorgt für Auf..." */
#define TXT_ZM_POLITIK_STEINMETZ_MB_TAETER_FEHLSCHLAG                          \
  0x1679 /* "$Z$[Eure Statue wird verhöhnt!$]$2A$BEure >Arbeit< ist zu..." */
#define TXT_ZM_POLITIK_STEINMETZ_MB_NEUTRAL_FUNKTIONIERT                       \
  0x167a /* "$Z$[Eine Statue wird enthüllt!$]$2A$BDer Zunftmeister der..." */
#define TXT_ZM_POLITIK_STEINMETZ_MB_NEUTRAL_FEHLSCHLAG                         \
  0x167b /* "$Z$[Dilletantismus!$]$2A$BDer Zunftmeister der Steinmetzt..." */
#define TXT_ZM_POLITIK_PARFUMEUR_INFOZEILE                                     \
  0x167c /* "Jemanden aus dem Amt >entfernen<!" */
#define TXT_ZM_POLITIK_PARFUMEUR_UEBERSCHRIFT                                  \
  0x167e /* "$Z$[Jemanden aus dem Amt >entfernen<!$]"; the character pick prompt of ai_GuildLevel3Entry for the second office 0x1e */
#define TXT_ZM_POLITIK_PARFUMEUR_MENUE                                         \
  0x167f /* "$BWollt Ihr als %s für %a versuchen, vermittels des >Duft..." */
#define TXT_ZM_POLITIK_PARFUMEUR_MB_TAETER_FUNKTIONIERT                        \
  0x1680 /* "$Z$[Ihr träufelt...$]$2A$B...einige Spritzer der >Geistig..." */
#define TXT_ZM_POLITIK_PARFUMEUR_MB_TAETER_FEHLSCHLAG                          \
  0x1681 /* "$Z$[Ihr tröpfelt daneben...$]$2A$B...und das wird von $8F..." */
#define TXT_ZM_POLITIK_PARFUMEUR_MB_NEUTRAL_FUNKTIONIERT                       \
  0x1682 /* "$Z$[Duft und Dummheit!$]$2A$BJemand tröpfelt $8FF%3N3$9FF..." */
#define TXT_ZM_POLITIK_PARFUMEUR_MB_NEUTRAL_FEHLSCHLAG                         \
  0x1683 /* "$Z$[Eine Verdummung scheitert!$]$2A$BJemand versucht, $8F..." */
#define TXT_ZM_POLITIK_PARFUMEUR_MB_OPFER_FUNKTIONIERT                         \
  0x1684 /* "$Z$[Ihr gebt Euer Amt auf!$]$2A$BJemand tröpelt Euch unbe..." */
#define TXT_ZM_POLITIK_PARFUMEUR_MB_OPFER_FEHLSCHLAG                           \
  0x1685 /* "$Z$[Eine Intrige gegen Euch scheitert!$]$2A$BJemand versu..." */
#define TXT_ZM_ALREADY_USED                                                    \
  0x1686 /* "Ihr habt diese Massnahme in diesem Jahr bereits benutzt..."; the town hall's guild power is used already (amt_CanUseMayorPower2 returns -1) */
#define TXT_PLAYERSET_CMD 0x1687            /* "%ia[Wichtige Personen...]" */
#define TXT_PLAYERSET_CLASS 0x1688          /* "Familie" */
#define TXT_PLAYERSET_FAMILY_HEAD 0x1690    /* "Eure Familie" */
#define TXT_PLAYERSET_FAMILY_MISC 0x1691    /* "Euer Vater" */
#define TXT_PLAYERSET_FRIENDS_HEAD 0x169b   /* "Eure Freunde" */
#define TXT_PLAYERSET_OPONNENTS_HEAD 0x169c /* "Eure Gegner" */
#define TXT_PLAYERSET_GELIEBTE_HEAD 0x169d  /* "Eure Liebschaften" */
#define TXT_PLAYERSET_COURT_HEAD 0x169e     /* "vs." */
#define TXT_PLAYERSET_COURT_MISCMALE 0x169f /* "Kläger" */
#define TXT_PLAYERSET_DUELL_HEAD 0x16a4     /* "Duell & Spionage" */
#define TXT_PLAYERSET_DUELL_MISC 0x16a5     /* "Duell" */
#define TXT_PLAYERSET_AMT1_HEAD 0x16a7      /* "Kandidatur auf %4s-Amt" */
#define TXT_PLAYERSET_AMT1_MISC 0x16a8      /* "Ernenner" */
#define TXT_PLAYERSET_AMT2_HEAD 0x16aa      /* "Abstimmungen" */
#define TXT_SKILL_LABELS_MISC 0x16ab        /* "%1N4$ATalent:%i" */
#define TXT_SKILL_LABELS_KAMPF 0x16ac       /* "$AKampf:$A" */
#define TXT_SKILL_LABELS_NUN 0x16ad         /* "Nacht&Nebel:$A" */
#define TXT_MN_TALENT_INFOZEILE 0x16ae      /* "Talent verbessern" */
#define TXT_MN_TALENT_UEBERSCHRIFT 0x16af   /* "$Z$[ Euer Talent >%s< $]$2A" */
#define TXT_MN_TALENT_VERBESSERNBILLIG                                         \
  0x16b0 /* "$ZAls >%1s< könnt Ihr für %a Eure Fähigkeiten im Talent >..." */
#define TXT_MN_TALENT_VERBESSERN                                               \
  0x16b1 /* "$ZWollt Ihr Euch für %a mit einer Fachlektüre zurückziehe..." */
#define TXT_TALENTE 0x16b7 /* "Verhandeln" */
#define TXT_TALENTE_HILFT_BEI                                                  \
  0x16c3 /* "$ZDieses Talent kann Euch zu so manchem Preisvorteil bei ..." */
#define TXT_SKILLMSG_HEAD 0x16c8 /* "$N$Z$[Neue Talentstufe$]$2A" */
#define TXT_SKILLMSG_TAL0                                                      \
  0x16c9 /* "Herzlichen Glückwunsch! Ihr habt Eure Fähigkeiten im$N>Ve..." */
#define TXT_SKILLMSG_TAL4                                                      \
  0x16e1 /* "Hurra, und Euch alles Gute! Ihr habt Eure Kenntnisse im T..." */
#define TXT_SKILLMSG_MAX                                                       \
  0x16ec /* "Ihr seid nun ein wirkliches Genie im Talent >Verhandeln<...." */
#define TXT_SKILLMSG_CMD 0x16f1        /* "%ia[Weiter]" */
#define TXT_SKILLMSG_SMALL_HEAD 0x16f2 /* "$N$Z$[Talentanstieg$]$2A" */
#define TXT_SKILLMSG_SMALL_TEXT                                                \
  0x16f3 /* "Gratulation! Ihr habt Eure Fähigkeiten im Talent >Verhand..." */
#define TXT_MN_SPIONAGE_INFOZEILE 0x16f8  /* "Spionage" */
#define TXT_MN_SPIONAGE_2D_AUSWAHL 0x16f9 /* "$ZWen wollt Ihr ausspionieren?" */
#define TXT_MN_SABOTAGE_INFOZEILE 0x16fe  /* "Sabotage" */
#define TXT_MN_SABOTAGE_2D_AUSWAHL                                             \
  0x16ff /* "$ZWelches Gebäude wollt Ihr sabotieren?" */
#define TXT_MN_SABOTAGE_MENUE                                                  \
  0x1700 /* "$Z$[Sabotage$]$N$B>%s<, meint die Gestalt. >%T, und da bl..." */
#define TXT_MN_SABOTAGE_FEEDBACK                                               \
  0x1701 /* "$N$Z$8FF%1N3$9FF kann sich schon mal Gedanken über den Ne..." */
#define TXT_MN_VERPRUEGELN_INFOZEILE 0x1706 /* "Jemanden verprügeln lassen" */
#define TXT_MN_VERPRUEGELN_2D_AUSWAHL                                          \
  0x1707 /* "$ZWen wollt Ihr verprügeln lassen?" */
#define TXT_MN_VERPRUEGELN_MENUE                                               \
  0x1708 /* "$Z$[Verprügeln$]$N$B>%s<, meint die Gestalt. >Für %T brin..." */
#define TXT_MN_VERPRUEGELN_FEEDBACK                                            \
  0x1709 /* "$N$Z$8FF%1N3$9FF sollte sich in nächster Zeit besser nich..." */
#define TXT_MN_FINSTERE_PREISE 0x1710 /* "Das wird teuer!" */
#define TXT_MN_FINSTERE_EVENT_AUSWIRKUNGEN_SPIONAGE                            \
  0x1733 /* "$Y$Z%s!$NGute Nachrichten! Euer Spion hat entdeckt, daß $..." */
#define TXT_MN_FINSTERE_EVENT_AUSWIRKUNGEN_SABOTAGE                            \
  0x1735 /* "$A$Z$[Sabotage!$]$N$BBumm! Eurem Saboteur ist es gelungen..." */
#define TXT_MN_FINSTERE_EVENT_AUSWIRKUNGEN_VERPRUEGELN                         \
  0x173a /* "$A$Z$[Verprügeln!$]$NDie von Euch beauftragten Schurken h..." */
#define TXT_MN_BEWEISE_SICHTEN_INFOZEILE 0x173e /* "Beweise sichten" */
#define TXT_MN_BEWEISE_SICHTEN_TITEL 0x173f     /* "$Z$2F$[Beweisbuch$]$N" */
#define TXT_MN_BEWEISE_SICHTEN_NICHT_VORHANDEN                                 \
  0x1741 /* "$2F$Z%3N1, leider besitzt Ihr zur Zeit kein Belastungsmat..." */
#define TXT_MN_BEWEISE_SICHTEN_DETAILS_TITEL 0x1742   /* "$Z$[%1N3$]" */
#define TXT_MN_BEWEISE_SICHTEN_DETAILS_AUSWAHL 0x1745 /* "%ia[Anklagen]$A" */
#define TXT_MN_BEWEISE_SICHTEN_TIMEOUT                                         \
  0x1747 /* "$N$Z$[Beweise$]$NEiner oder mehrere Eurer Beweise gegen $..." */
#define TXT_MN_BEWEISE_SICHTEN_BEWEIS 0x1748 /* "Beweis" */
#define TXT_MN_BEWEISE_SICHTEN_IMMUN 0x174a  /* "$ZAmtsimmunität!!!" */
#define TXT_MN_BESTECHEN_INFOZEILE 0x174b    /* "Bestechen" */
#define TXT_MN_BESTECHEN_AUSWAHL                                               \
  0x174d /* "$Z$[Bestechung$]$2A$8FF%1N3$9FF soll$N$2>%m$3>%w$N$0>aus ..." */
#define TXT_MN_BESTECHEN_2D_AUSWAHL                                            \
  0x174f /* "$ZWen möchtet Ihr >etwas freundlicher stimmen<" */
#define TXT_MN_BESTECHEN_MB_OPFER                                              \
  0x1751 /* "$N$Z$[Bestechung$]$NIhr werdet von $8FF%1N3$9FF mit %T be..." */
#define TXT_M2_REPLACE_FALL_1 0x1752 /* "Beweis" */
#define TXT_M2_BEWEISE_FEHLEN                                                  \
  0x1756 /* "$NLeider besitz Ihr gegen $8FF%4N3$9FF keine Beweise." */
#define TXT_MN_DROHBRIEF_INFOZEILE 0x1757  /* "Drohbrief verfassen" */
#define TXT_MN_DROHBRIEF_2D_AUSWAHL 0x1758 /* "$ZWem wollt Ihr drohen?" */
#define TXT_MN_DROHBRIEF_INTRO                                                 \
  0x1759 /* "$Z$[Drohbrief!$]$N$BIhr haltet %i %s gegen $8FF%4N3$9FF i..." */
#define TXT_MN_DROHBRIEF_EVENT_OPFER                                           \
  0x175a /* "$Z$[Drohbrief!$]$N$B$8FF%1N3$9FF droht Euch mit einem Bew..." */
#define TXT_MN_DROHBRIEF_EVENT_TAETER                                          \
  0x175b /* "$Z$[Drohbrief!$]$N$BGute Nachrichten! Euer Drohbrief hat ..." */
#define TXT_MN_DROHBRIEF_EVENT_ENDE                                            \
  0x175d /* "$Z$[Drohbrief!$]$NEure Drohung gegen $8FF%4N3$9FF ist abg..." */
#define TXT_MN_ANSCHWAERZEN_INFOZEILE 0x175e /* "Jemanden anschwärzen" */
#define TXT_MN_ANSCHWAERZEN_2D_AUSWAHL                                         \
  0x175f /* "$ZWen wollt Ihr anschwärzen?" */
#define TXT_MN_ANSCHWAERZEN_INTRO                                              \
  0x1761 /* "$Z$[Anschwärzen!$]$N$BWollt Ihr Euch mit %i %s für 3 $a a..." */
#define TXT_MN_ANSCHWAERZEN_EVENT_MITTLER                                      \
  0x1763 /* "$N$Z$[Anschwärzen!$]$N$B$8FF%1N3$9FF möchte $8FF%4N3$9FF ..." */
#define TXT_MN_ANSCHWAERZEN_EVENT_ANTWORT                                      \
  0x1764 /* "$Z$[Anschwärzen!$]$NGute Nachrichten: $8FF%1N3$9FF schenk..." */
#define TXT_MN_FEST_INFOZEILE 0x1766 /* "Ein Fest geben" */
#define TXT_MN_FEST_INTRO                                                      \
  0x1769 /* "$Z$[Ein Fest geben$]$N$ZIhr habt die folgenden Personen z..." */
#define TXT_MN_FEST_EVENT_EINLADUNG                                            \
  0x1770 /* "$ZEinladung zu einem Fest$N$BIch, %1N3, gebe mir die Ehre..." */
#define TXT_MN_FEST_TITEL_ESSEN                                                \
  0x1772 /* "$Z$[Ein Fest geben$]$NWählt das Festmenü$2A" */
#define TXT_MN_FEST_ESSEN 0x1773 /* "Wildbret und die erlesensten Weine" */
#define TXT_MN_FEST_TITEL_MUSIK                                                \
  0x1779                           /* "$Z$[Euer Fest$]$NMusiker wählen$2A" */
#define TXT_MN_FEST_MUSIKER 0x177a /* "Ein kongenialer Komponist" */
#define TXT_MN_FEST_FEEDBACK                                                   \
  0x1780 /* "$Z$[Ein Fest geben$]$N$ZEuer Fest findet im %D statt.$A$Z..." */
#define TXT_MN_FEST_EINLADUNG_ANGENOMMEN                                       \
  0x1785 /* "$ZEure Einladung zum Fest!$N$B>Vielen Dank für die Einlad..." */
#define TXT_MN_FEST_EINLADUNG_ABGELEHNT                                        \
  0x1786 /* "$ZEure Einladung zum Fest!$N$B>Vielen Dank für die Einlad..." */
#define TXT_MN_FEST_EVENT_AUSGANG                                              \
  0x1787 /* "$Z$[Euer Fest$]$N$BEure Festlichkeit ist ausgeklungen und..." */
#define TXT_MN_FEST_NEUTRAL 0x178f /* "meinte: >Euer Fest ist ganz nett!<" */
#define TXT_MN_GEBAEUDE_MENUE                                                  \
  0x179e /* "$C$Z%E %1G$N$BDas Gebäude ist in %s Zustand und %s %T wer..." */
#define TXT_MN_GEBAEUDE_MENUE_ARBEITERUNTERKUNFT 0x17a2 /* "Bewohner:$R%i$N" */
#define TXT_MN_GEBAEUDE_MENUE_C_VERKAUFEN 0x17a4 /* "$2T%ia[Verkaufen]$A" */
#define TXT_MN_GEBAEUDE_MENUE_C_RENOVIEREN                                     \
  0x17a5 /* "$2T%ia[Renovieren lassen]$A" */
#define TXT_MN_GEBAEUDE_MENUE_C_ABREISSEN 0x17a6 /* "$2T%ia[Abreißen]$A" */
#define TXT_MN_GEBAEUDE_MENUE_C_VERKAUFEN_CANCEL                               \
  0x17a7 /* "$2T%ia[Verkaufs-Angebot zurückziehen.]$A" */
#define TXT_MN_GEBAEUDE_MENUE_C_RAEUME                                         \
  0x17a8 /* "$2T%ia[Neue Räume einrichten.]$A" */
#define TXT_MN_GEBAEUDE_MENUE_C_WOHNSITZ_FESTLEGEN                             \
  0x17a9 /* "$2T%ia[als Wohnsitz festlegen]$A" */
#define TXT_MN_GEBAEUDE_MENUE_C_KAUFEN 0x17aa /* "$2T%ia[Kaufen]$A" */
#define TXT_MN_GEBAEUDE_MENUE_C_UPGRADEN                                       \
  0x17ab /* "$2T%ia[Gebäude um eine Stufe aufwerten]$A" */
#define TXT_MN_GEBAEUDE_MENUE_C_ERWEITERN 0x17ac /* "$2T%ia[Anbauen]$A" */
#define TXT_MN_GEBAEUDE_MENUE_C_KAUFANGEBOT                                    \
  0x17ad /* "$2T%ia[Kaufangebot machen]$A" */
#define TXT_MN_GEBAEUDE_MENUE_C_ZUR_PACHT 0x17af /* "$2T%ia[Verkaufen]$A" */
#define TXT_MN_GEBAEUDE_MENUE_C_BRAND_LOESCHEN                                 \
  0x17b0                               /* "$2T%ia[Brand löschen]$A" */
#define TXT_MN_GEBAEUDE_ZUSTAND 0x17b1 /* "dem prächtigsten" */
#define TXT_MN_GEBAEUDE_WERT 0x17bb /* "fürstliche" */
#define TXT_MN_GEBAEUDE_VERKAUFEN                                              \
  0x17c5 /* "$BWieviel wollt Ihr für %E %4G beim Rathaus veranschlagen..." */
#define TXT_MN_GEBAEUDE_ABREISSEN                                              \
  0x17c7 /* "$A$Z$[Gebäude abreissen$]$N$BWollt Ihr %E %4G dem Erdbode..." */
#define TXT_MN_GEBAEUDE_RENOVIEREN                                             \
  0x17c8 /* "$BWas wollt Ihr mit %3E %3G tun?$N%ia[Flickschusterei für..." */
#define TXT_MN_GEBAEUDE_RENOVIEREN_NICHT_MOEGLICH                              \
  0x17ca /* "$NEure Gebäude ist bereits$Ain tadellosem Zustand.$AEine ..." */
#define TXT_MN_GEBAEUDE_RENOVIEREN_FB_FERTIG                                   \
  0x17cb /* "$Z$N$[Renovierung$]$NDie Renovierung %E %2s wurde abgesch..." */
#define TXT_MN_GEBAEUDE_VERKAUFEN_ZURUECKZIEHEN                                \
  0x17cc /* "$BWollt Ihr Euer Verkaufs-Angebot zurückziehen, %4E %4G f..." */
#define TXT_MN_GEBAEUDE_RAEUME_ERWEITERN 0x17ce /* "$C$Z$[Raum einrichten$]" */
#define TXT_MN_GEBAEUDE_RAEUME_ERWEITERN_RAUM 0x17d4 /* "Raum" */
#define TXT_MN_GEBAEUDE_GEB_UPGRADEN                                           \
  0x17d5 /* "$Z$[Gebäude aufwerten$]$N$BWollt Ihr für %T %E %4G zur %s..." */
#define TXT_MN_GEBAEUDE_KAUFEN                                                 \
  0x17db /* "$Z$[Gebäude kaufen$]$N$BWollt Ihr wirklich $8FF%2N3$9FF %..." */
#define TXT_MN_GEBAEUDE_KAUFANGEBOT                                            \
  0x17de /* "$BWieviel wollt Ihr $8FF%2N3$9FF für %b %4G bieten?$NAnge..." */
#define TXT_MN_GEBAEUDE_AUSWIRKUNGEN 0x17e0 /* "$Z$[%E %1G$]" */
#define TXT_MN_GEBAEUDE_ZUR_PACHT                                              \
  0x17e3 /* "$Z$[%E %1G$]$NWollt Ihr %E %4G für %T an die Stadt verkau..." */
#define TXT_MN_GEBAEUDE_BRAND_LOESCHEN 0x17e4 /* "$Z$[%E %1G$]" */
#define TXT_MN_GEBAEUDE_EVENT_VERKAUFT                                         \
  0x17e6 /* "$Z%E %1G$N$B$8FF%1N3$9FF hat das Gebäude für die von Euch..." */
#define TXT_MN_GEBAEUDE_EVENT_UPGRADE                                          \
  0x17e7 /* "$Z$[Gebäude erweitern$]$N$L%E %1G ist nun fertig erweiter..." */
#define TXT_MN_GEBAEUDE_EVENT_KAUFANGEBOT                                      \
  0x17e8 /* "$N$8FF%1N3$9FF bietet Euch für %E %4G stattliche %T!$AWol..." */
#define TXT_MN_GEBAEUDE_EVENT_KAUFANGEBOT_ANGENOMMEN                           \
  0x17e9 /* "$Z$[Herzlichen Glückwunsch!$]$N$8FF%1N3$9FF nimmt Eurer A..." */
#define TXT_MN_GEBAEUDE_EVENT_KAUFANGEBOT_ABGELEHNT                            \
  0x17ea /* "$Z$[Schade$]$N$8FF%1N3$9FF lehnt Eurer Kaufangebot für %b..." */
#define TXT_MN_GEBAEUDE_BAUEN_UEBERSCHRIFT                                     \
  0x17eb /* "$Z$[Gebäude bauen$]$N$L" */
#define TXT_MN_GEBAEUDE_BAUEN_MB                                               \
  0x17ef /* "Wollt Ihr für %T %u %4s bauen lassen?$ADas wird ca. %i Ja..." */
#define TXT_MN_GEBAEUDE_BAUEN_FEEDBACK                                         \
  0x17f0 /* "Für diese Art von Gebäude steht leider kein Bauplatz zur ..." */
#define TXT_MN_GEBAEUDE_BAUEN_BEREITS_VORHANDEN                                \
  0x17f2 /* "Ihr besitzt bereits einen Wohnsitz dieser Ausbaustufe!$AW..." */
#define TXT_MN_GEBAEUDE_EVENT_ZU_VERKAUFEN                                     \
  0x17f4 /* "$A$Z$[Gebäude zum Verkauf$]$N$8FF%1N3$9FF bietet %b %4G f..." */
#define TXT_MN_GEBAEUDE_EVENT_BRAND                                            \
  0x17f7 /* "$A$[Gott sei Dank$]$NEure Löschversuche haben Erfolg geze..." */
#define TXT_MN_STATUEN_MENUE                                                   \
  0x17f9 /* "$C$Z%E %1G$N$BDie Statue ist in %s Zustand und %s %T wert.$A" */
#define TXT_MN_KRAEUTER_INFOZEILE 0x17fd    /* "Ingredenzien suchen" */
#define TXT_MN_KRAEUTER_UEBERSCHRIFT 0x17fe /* "$Z$[Ingredenzien suchen$]$N" */
#define TXT_MN_KRAEUTER_SUCHEN 0x17ff       /* "%i Arbeiter sucht %s" */
#define TXT_MN_KRAEUTER_KEIN_ARBEITER                                          \
  0x1801 /* "$2AIhr müßt zuerst einen Arbeiter auswählen..." */
#define TXT_MN_KRAEUTER_EVENT_GEFUNDEN                                         \
  0x1802 /* "$A$Z$[%s$]$N$BEiner Eurer Kräutersammler ist in %E %4G zu..." */
#define TXT_MN_KRAEUTER_EVENT_GEFUNDEN_KEIN_PLATZ                              \
  0x1804 /* "$A$Z$[%s$]$N$BEiner Eurer Kräutersammler ist in %E %4G zu..." */
#define TXT_MN_GETIER_INFOZEILE 0x1805    /* "Getier fangen" */
#define TXT_MN_GETIER_UEBERSCHRIFT 0x1806 /* "$Z$[Getier fangen$]$N" */
#define TXT_MN_GETIER_FANGEN 0x1807       /* "%i Arbeiter fängt %s" */
#define TXT_MN_GETIER_EVENT_GEFUNDEN                                           \
  0x1809 /* "$A$Z$[%s$]$N$BEiner Eurer Angestellten hat im Keller %E %..." */
#define TXT_WS_INFOZEILE                                                       \
  0x1873 /* "Eine Partie >17< spielen"; the hover text of the contact_WUERFELSPIEL plate (the tavern listener 0x599af0) */
#define TXT_WS_INTRO 0x1874 /* "$Z$[Würfelspiel$]" */
#define TXT_WS_INTRO_NO_OPPONENT                                               \
  0x1875 /* "$A$ZDer Würfeltisch ist leer, schaut ein anderes mal vorb..." */
#define TXT_WS_INTRO_START                                                     \
  0x1876 /* "$A$ZSeid gegrüßt. Nun, habt Ihr Lust, mit mir eine Partie..." */
#define TXT_WS_INTRO_RULES                                                     \
  0x1877 /* "%ia[Erklärt mir doch bitte die Regeln.]$A" */
#define TXT_WS_INTRO_PLAY 0x1878 /* "%ia[Nur zu, her mit den Würfeln!]$A" */
#define TXT_WS_INTRO_DONT_PLAY 0x1879 /* "%in[Lieber nicht.]$A" */
#define TXT_WS_MODE 0x187a            /* "$L%ia[Um wenig Geld spielen]$A" */
#define TXT_WS_BANK_PLAYER                                                     \
  0x187d /* "$ZDamit bin ich einverstanden, der Einsatz beträgt %T.$NI..." */
#define TXT_WS_BANK_NPC                                                        \
  0x187e /* "$ZEinverstanden. Ich bin die Bank, der Einsatz beträgt %T..." */
#define TXT_WS_CONTINUE 0x187f /* "$L%ia[So laßt uns beginnen...]$A" */
#define TXT_WS_GAME_CMD_PLAY_AND_PAY                                           \
  0x1880 /* "$L%ia[Um %T erhöhen und weiterwürfeln]$A" */
#define TXT_WS_GAME_CMD_ENOUGH                                                 \
  0x1881 /* "$L%ia[Meine Würfel sind gut - um %T erhöhen]$A" */
#define TXT_WS_GAME_CMD_RETREAT 0x1882 /* "$L%in[Ich gebe auf...]$A" */
#define TXT_WS_GAME_EVT_FIRST 0x1883   /* "$Z%s würfelt..." */
#define TXT_WS_GAME_EVT_PLAY_AND_PAY                                           \
  0x1884 /* "$Z%s erhöht den Einsatz um %T und würfelt..." */
#define TXT_WS_GAME_EVT_ENOUGH                                                 \
  0x1885 /* "$Z%s erhöht den Einsatz um %T und grinst..." */
#define TXT_WS_GAME_EVT_RETREAT                                                \
  0x1886 /* "$Z%s schüttelt den Kopf und gibt auf..." */
#define TXT_WS_WINNER_PLAYER                                                   \
  0x1887 /* "$ZGlückwunsch, das Glück war Euch hold und Ihr gewinnt de..." */
#define TXT_WS_WINNER_NPC                                                      \
  0x1888 /* "$ZLeider seid Ihr nicht mit Glück gesegnet, Euer Verlust ..." */
#define TXT_WS_REGELN 0x1889 /* "$Z$[Regeln zum Würfelspiel >17<$]$N" */
#define TXT_MN_STAMMTISCH_INFOZEILE                                            \
  0x188b /* "Stammtisch"; the hover text of the contact_STAMMTISCH plate (0x599af0) */
#define TXT_MN_STAMMTISCH_MENUE                                                \
  0x188c /* "$Z$[Stammtisch$]$NAm Stammtisch %b %2G treffen sich regel..." */
#define TXT_MN_STAMMTISCH_ACTION 0x188f /* "$L%ia[Am Stammtisch teilnehmen]" */
#define TXT_MN_STAMMTISCH_NOTICE                                               \
  0x1891 /* "$LIhr nehmt bereits an einem anderen Stammtisch teil." */
#define TXT_MN_STAMMTISCH_MB_WIRT_EXEC                                         \
  0x1893 /* "$A$Z$[Stammtisch!$]$NDurch die Zeche der Stammtischrunde ..." */
#define TXT_MN_STAMMTISCH_MB_WIRT_ADD                                          \
  0x1894 /* "$A$Z$[Stammtisch!$]$NIn %E %3G schließt sich %1N3 dem Sta..." */
#define TXT_MN_STAMMTISCH_MB_WIRT_SUB                                          \
  0x1895 /* "$A$Z$[Stammtisch!$]$NIn %E %3G verläßt %1N3 den Stammtisc..." */
#define TXT_MN_STAMMTISCH_MB_WIRT_MAX                                          \
  0x1896 /* "Damit ist der Stammtisch voll besetzt." */
#define TXT_MN_STAMMTISCH_MB_WIRT_MIN                                          \
  0x1897 /* "Dadurch ist Euer Stammtisch nun leer." */
#define TXT_MN_STAMMTISCH_MB_HPLR_NEW                                          \
  0x1898 /* "$N$Z$[Stammtisch!$]$NIn %b %3G wird eine neue Stammtischr..." */
#define TXT_MN_STAMMTISCH_MB_HPLR_POS                                          \
  0x1899 /* "$N$Z$[Stammtisch!$]$NIn %b %3G ist ein Platz am Stammtisc..." */
#define TXT_MN_STAMMTISCH_MB_MBER_EXEC                                         \
  0x189a /* "$N$Z$[Stammtisch!$]$NEure Zeche am Stammtisch in %b %3G b..." */
#define TXT_MN_STAMMTISCH_MB_MBER_ADD                                          \
  0x189b /* "$N$Z$[Stammtisch!$]$NIn %b %3G kommt %1N3 zu Eurer Stammt..." */
#define TXT_MN_STAMMTISCH_MB_MBER_SUB                                          \
  0x189c /* "$N$Z$[Stammtisch!$]$NIn %b %3G verläßt %1N3 Eure Stammtis..." */
#define TXT_MN_STAMMTISCH_MB_MBER_DEL                                          \
  0x189d /* "$N$Z$[Stammtisch!$]$NEure Stammtischrunde in %b %3G wurde..." */
#define TXT_MN_STAMMTISCH_FB_MBER_ADD                                          \
  0x189e /* "$N$Z$[Stammtisch!$]$NIhr wurdet in die Stammtischrunde %b..." */
#define TXT_MN_STAMMTISCH_FB_MBER_NOP                                          \
  0x189f /* "$N$Z$[Stammtisch!$]$NLeider hat man Euer Aufnahmegesuch i..." */
#define TXT_MN_VERZEHR_EVENT                                                   \
  0x18a1 /* "$Y$Z$[Wirtshausbetrieb$]$N$BDie Gäste %E %2G sind mit dem..." */
#define TXT_MN_VERZEHR_ERGEBNIS                                                \
  0x18a2 /* "$Y$Z$[Wirtshausbetrieb$]$N$BDie Gäste %E %2G sind mit dem..." */
#define TXT_MN_DUNKLE_ECKE_HEAD 0x18a3 /* "$Z$[Klatsch und Tratsch$]" */
#define TXT_MN_DUNKLE_ECKE_INFO 0x18a5 /* "%s für %T" */
#define TXT_MN_DUNKLE_ECKE_STATUS                                              \
  0x18a7 /* "$L%ia[Einen Spion losschicken ...]" */
#define TXT_MN_DUNKLE_ECKE_EVENT                                               \
  0x18a9 /* "$Z$[Dunkle Ecke$]$NEure Spione waren erfolgreich, Ihr erh..." */
#define TXT_MN_DUNKLEECKE_INFOZEILE                                            \
  0x18ab /* "Mit dem finst'ren Gesellen sprechen"; the hover text of the ob_DUNKLE_ECKE plate (0x599af0) */
#define TXT_MN_KREDITE_INFOZEILE 0x18c8           /* "Kredite" */
#define TXT_MN_KREDITE_NEHMER_UEBERSCHRIFT 0x18c9 /* "$0F$Z$[Eure Kredite$]" */
#define TXT_MN_KREDITE_NEHMER_EINLEITUNG                                       \
  0x18ca /* "$1FBei %2N3 %1G habt Ihr %i von insgesamt %i Krediten lau..." */
#define TXT_MN_KREDITE_NEHMER_OPTIONEN 0x18ce /* "Kredit nehmen" */
#define TXT_MN_KREDITE_NEHMER_NEHMEN 0x18d0   /* "$Z$[Angebotene Kredite$]" */
#define TXT_MN_KREDITE_NEHMER_NEHMEN_RUECKMELDUNG                              \
  0x18d4 /* "$2A$ZIhr nehmt den Kredit..." */
#define TXT_MN_KREDITE_NEHMER_TILGEN                                           \
  0x18d5 /* "$Z$[Kredit tilgen$]$2A$BWollt Ihr Euren Kredit über %T nu..." */
#define TXT_MN_KREDITE_NEHMER_ANZEIGE                                          \
  0x18d6 /* "$2A $ZKredit über %T$A$Zzu %i%% Zinsen$A$ZRückzahlbar bis %D" */
#define TXT_MN_KREDITE_NEHMER_EVENTS_GENOMMEN                                  \
  0x18d7 /* "$Z$[Ein Kredit wurde genommen!$]$N$B$8FF%1N3$9FF hat in %..." */
#define TXT_MN_KREDITE_NEHMER_EVENTS_GETILGT                                   \
  0x18d8 /* "$Z$[Ein Kredit wurde getilgt!$]$N$B$8FF%1N3$9FF hat in %E..." */
#define TXT_MN_KREDITE_GEBER_UEBERSCHRIFT                                      \
  0x18d9                                     /* "$0F$Z$[Gegebene Kredite$]" */
#define TXT_MN_KREDITE_GEBER_OPTIONEN 0x18db /* "Personen" */
#define TXT_MN_KREDITE_GEBER_ANZEIGE_PERSONEN                                  \
  0x18de /* "$B$0FKreditnehmer: $RSumme in %S:$2A" */
#define TXT_MN_KREDITE_GEBER_FREIGABE                                          \
  0x18e5 /* "$Z$[Zinsen und freigegebene Mittel$]" */
#define TXT_MN_KREDITE_EVENTS_NEHMER_TOT                                       \
  0x18e7 /* "$Z$[Welch Unglück!$]$N$BEiner Eurer Schuldner ist verstor..." */
#define TXT_MN_KREDITE_EVENTS_ZINS_PFAENDUNG                                   \
  0x18e8 /* "$A$[Pfändung$]$NZinsen über %T wurde diese Runde fällig!$A" */
#define TXT_MN_KREDITE_EVENTS_KREDIT_FAELLIG                                   \
  0x18e9 /* "$A$[Kredittilgung$]$NDer Kredit über %T wurde diese Runde..." */
#define TXT_MN_KREDITE_EVENTS_KREDIT_PFAENDUNG                                 \
  0x18ea /* "$A$[Pfändung$]$NDer Kredit über %T wurde diese Runde fäll..." */
#define TXT_MN_KREDITE_EVENTS_NICHT_GENUG_GELD                                 \
  0x18eb /* "Da Euer Barvermögen nicht ausreichte, wurden Euch Waren u..." */
#define TXT_MN_VERMOEGENSUEBERSICHT_INFOZEILE                                  \
  0x18ec /* "$ZFinanzinformationen" */
#define TXT_MN_VERMOEGENSUEBERSICHT_UEBERSCHRIFT                               \
  0x18ed /* "$Z$[Finanzinformationen$]" */
#define TXT_MN_VERMOEGENSUEBERSICHT_PERSON                                     \
  0x18ee /* "$Z%2N3 Vermögen und Besitztümer$N" */
#define TXT_MN_VERMOEGENSUEBERSICHT_PERSON_GEBAEUDE                            \
  0x18f2 /* "$Z$N%1N1 besitzt keine Gebäude" */
#define TXT_MN_VERMOEGENSUEBERSICHT_PERSON_KREDITE                             \
  0x18f3 /* "$Z$N%1N1 nimmt zur Zeit keine Kredite" */
#define TXT_MN_GELDWECHSEL_INFOZEILE 0x18f4 /* "Geldwechsel" */
#define TXT_MN_GELDWECHSEL_NEHMER_UEBERSCHRIFT                                 \
  0x18f5 /* "$0F$Z$[Geldwechsel$]" */
#define TXT_MN_GELDWECHSEL_NEHMER_EINLEITUNG                                   \
  0x18f6 /* "Die Wechselgebühren betragen %i%% für den Tausch von oder..." */
#define TXT_MN_GELDWECHSEL_NEHMER_INFOZEILE_START                              \
  0x18f7 /* "Welche Währung wollt Ihr tauschen?" */
#define TXT_MN_GELDWECHSEL_NEHMER_INFOZEILE_ACTION                             \
  0x18f8 /* "Mit %i %3s kaufen..." */
#define TXT_MN_GELDWECHSEL_NEHMER_INFOZEILE_ERGEBNIS                           \
  0x18fc /* "Wählt eine andere Währung!" */
#define TXT_MN_GELDWECHSEL_GEBER_UEBERSCHRIFT                                  \
  0x1900 /* "$0F$Z$[Währungen nachkaufen$]" */
#define TXT_MN_GELDWECHSEL_GEBER_UNTERWEGS                                     \
  0x1901 /* "Euer Geldbote ist nach %s unterwegs..." */
#define TXT_MN_GELDWECHSEL_GEBER_EINLEITUNG                                    \
  0x1902 /* "$1F$ZEure Wechselgebühren betragen %i%%.$N" */
#define TXT_MN_GELDWECHSEL_GEBER_OPTIONEN 0x1906 /* "Gebühren ändern" */
#define TXT_MN_GELDWECHSEL_GEBER_OPTIONEN_UEBERSCHRIFT                         \
  0x1908 /* "$Z$[Wechselgebühren ändern$]" */
#define TXT_MN_GELDWECHSEL_GEBER_OPTIONEN_GELDBOTE                             \
  0x1909 /* "$Z$[Geldboten losschicken$]$2A$BWollt Ihr Euren Geldboten..." */
#define TXT_MN_GELDWECHSEL_GEBER_OPTIONEN_GELDBOTE_KEIN_GELD                   \
  0x190a /* "$9AZur Zeit ist kein Geld in %E %3G vorrätig." */
#define TXT_MN_GELDWECHSEL_GEBER_EVENTS                                        \
  0x190b /* "$2A $Z$[Euer Geldbote ist zurück!$]$NEuer Geldbote ist au..." */
#define TXT_MN_PAMPHLET_INFOZEILE                                              \
  0x190c /* "Jemanden per Pamphlet verunglimpfen" */
#define TXT_MN_PAMPHLET_ERROR1                                                 \
  0x190e /* "$N$Z$[Jemanden verunglimpfen$]$NAuf dem >Schwarzem Brett<..." */
#define TXT_MN_PAMPHLET_ERROR2                                                 \
  0x190f /* "$N$Z$[Jemanden verunglimpfen$]$NIhr habt gegen %4N3 berei..." */
#define TXT_MN_PAMPHLET_MENU                                                   \
  0x1910 /* "$Z$[%1N1 verunglimfen$]$2AWollt Ihr $8FF%4N3$9FF am schwa..." */
#define TXT_MN_PAMPHLET_SCHWARZES_BRETT 0x1912 /* "$Z$[Bekanntmachungen$]" */
#define TXT_MN_PAMPHLET_SCHWARZES_BRETT_WINDOWINHALT                           \
  0x1913 /* "$Z$Y%s$N$Rgez. %1N3$N" */
#define TXT_MN_PAMPHLET_SCHWARZES_BRETT_VERUNGLIMPFUNG                         \
  0x1916 /* ">'Ne Knollennas' nenn' ich mein Eigen,$Aein' jeden Tag mu..." */
#define TXT_MN_MEISTERBRIEF_NEW0 0x1934 /* "$Z$[Eure Meister$]" */
#define TXT_MN_MEISTERBRIEF_NEW1 0x1935 /* "Jahresbudget" */
#define TXT_MN_MEISTERBRIEF_NEW2 0x1936 /* "Verblieben" */
#define TXT_MN_MEISTERBRIEF_INFORMATION                                        \
  0x1938 /* "$Z$[Kein Meister!$]$2A$BIhr habt weder die berufliche Qua..." */
#define TXT_MN_MEISTERBRIEF_INFORMATION_INSERAT_RUECKMELDUNG                   \
  0x1939 /* "$ZIhr gebt ein Inserat beim Rathaus auf:$N>Suche dringend..." */
#define TXT_MN_MEISTERBRIEF_MENU 0x1949 /* "$Z$[Meisterbrief$]$2A" */
#define TXT_MN_MEISTERBRIEF_MENU_UNDTSCHUESS                                   \
  0x194c /* "%ia[%3N4 %1N1 rauswerfen!]$N" */
#define TXT_MN_MEISTERBRIEF_MENU_WIRD_GESUCHT                                  \
  0x194e /* "$BIhr laßt gerade nach einem Meister suchen.$AHabt etwas ..." */
#define TXT_MN_MEISTERBRIEF_MENU_AKTIV 0x194f /* "%ic %1N1: %s$2A" */
#define TXT_MN_MEISTERBRIEF_MENU_AKTIV_FREIGABE                                \
  0x1951 /* "Hält besser die Klappe!" */
#define TXT_MN_MEISTERBRIEF_MENU_BUDGET                                        \
  0x1953 /* "%2N1 Budget soll betragen: %m$2A" */
#define TXT_MN_MEISTERBRIEF_MENU_PERSONAL 0x1954 /* "%ic %1N1: %s $2A" */
#define TXT_MN_MEISTERBRIEF_MENU_KARREN 0x1957   /* "%ic %1N1: %s $2A" */
#define TXT_MN_MEISTERBRIEF_MENU_UPGRADES 0x195a /* "%ic %1N1: %s $2A" */
#define TXT_MN_MEISTERBRIEF_MENU_FORBIDDEN                                     \
  0x195e /* "$Z$[Kein Meister möglich$]$2AIhr könnt in einem Bankhaus ..." */
#define TXT_MN_ABLASSKAUF_INFOZEILE 0x195f /* "Einen Ablaß kaufen" */
#define TXT_MN_ABLASSKAUF_MENU 0x1960      /* "$Z$[Ablaßbrief erwerben$]$2A" */
#define TXT_MN_ABLASSKAUF_TOP5                                                 \
  0x1964 /* "$N$ZDamit seid Ihr mit einer Gesamtsumme von %T auf$N- Pl..." */
#define TXT_MN_TOP5_INFOZEILE 0x196a  /* "TOP-5 einsehen" */
#define TXT_MN_TOP5_UEBERSICHT 0x196b /* "$Z$[Top-5-Ablaßkäufer$]$2A$B" */
#define TXT_MN_TAUFE_NO                                                        \
  0x1970 /* "$Z$[Taufe$]$N$BIhr habt den gleichen Glauben wie der Kirc..." */
#define TXT_MN_TAUFE_MENU                                                      \
  0x1971 /* "$Z$[Taufe$]$N$B%1N1, wollt Ihr Euch wahrhaftig für %T %s ..." */
#define TXT_MN_TAUFE_FB                                                        \
  0x1973 /* "$ZHerzlichen Glückwunsch! Von heute an seid Ihr %s!" */
#define TXT_MN_TAUFE_EVENT_KIRCHENBESITZER                                     \
  0x1974 /* "$Z$[Ihr tauft jemanden!$]$N$B%1N3 hat sich bei Euch taufe..." */
#define TXT_MN_BESITZERTAUFE_INFOZEILE 0x1975 /* "Euren Glauben wechseln" */
#define TXT_MN_BESITZERTAUFE_MENU                                              \
  0x1976 /* "$Z$[Glaubenswechsel$]$N$B%1N3, wollt Ihr wahrhaftig für %..." */
#define TXT_MN_BESITZERTAUFE_FB_ANDERE                                         \
  0x1978 /* "$Z$[Ein Glaubenswechsel!$]$N$B%1N3 hat in %b %3G den Glau..." */
#define TXT_MN_BESITZERTAUFE_FB_ICH                                            \
  0x1979 /* "$Z$[Halleluja!$]$N$BIhr wechselt Euren Glauben und seit m..." */
#define TXT_MN23_TAUFE_SUB 0x197a                /* "katholisch" */
#define TXT_MN23_TAUFE_SUB_1517 0x197c           /* "katholisch" */
#define TXT_MN_BEICHTE_INFOZEILE 0x197e          /* "Beichten" */
#define TXT_MN_BEICHTE_MENU 0x197f               /* "$Z$[Beichten$]$N" */
#define TXT_MN_SPENDENKAESTCHEN_INFOZEILE 0x1985 /* "Etwas spenden" */
#define TXT_MN_SPENDENKAESTCHEN_MENU 0x1986      /* "$Z$[Geld spenden$]$2A" */
#define TXT_MN_GOTTESDIENST_INIT_INFOZEILE                                     \
  0x198d /* "Den Gottesdienst vorbereiten" */
#define TXT_MN_GOTTESDIENST_INIT_KANZEL_THEMA_BESTIMMT                         \
  0x198e /* "$Z$[Gottesdienst vorbereiten$]$N$ZIhr habt für Euren näch..." */
#define TXT_MN_GOTTESDIENST_INIT_A 0x1990 /* "verwerflichen" */
#define TXT_MN_GOTTESDIENST_INIT_B 0x1998 /* "Spiele" */
#define TXT_MN_GOTTESDIENST_INIT_KANZEL_KEIN_THEMA                             \
  0x19a0 /* "$Z$[Gottesdienst vorbereiten$]$2ADer nächste Gottesdienst..." */
#define TXT_MN_GOTTESDIENST_INIT_KANZEL_KEIN_THEMA_JA                          \
  0x19a2 /* "$ZGottesdienst" */
#define TXT_MN_GOTTESDIENST_INIT_KANZEL_GOTTESDIENST_START                     \
  0x19a5 /* "$Z$[Gottesdienst vorbereiten$]$2AWollt Ihr für %a den näc..." */
#define TXT_MN_GOTTESDIENST_ABRECHNUNG                                         \
  0x19a7 /* "$A$Z$[Gottesdienst$]$2A$ZDer heutige Gottesdienst brachte..." */
#define TXT_MN_GELAGE_UEBERSCHRIFT 0x19a9 /* "$Z$[Gelage geben$]$N" */
#define TXT_MN_GELAGE_MENUE                                                    \
  0x19aa /* "$BWieviel Geld wollt Ihr in das Gelage investieren? Beden..." */
#define TXT_MN_GELAGE_EVENT                                                    \
  0x19ab /* "$AIn %E %2G hat das Gelage stattgefunden...$NEure Arbeite..." */
#define TXT_MN_KERKERPLAN_INFOZEILE 0x19ac    /* "Kerkerplan einsehen" */
#define TXT_MN_KERKERPLAN_UEBERSCHRIFT 0x19ad /* "$Z$[Kerkerplan$]$N" */
#define TXT_MN_KERKERPLAN_MENUE 0x19ae        /* "$LZelle %i: $R%1N2" */
#define TXT_MN_KERKER_BESTECHEN_INFOZEILE                                      \
  0x19b0 /* "Kerkermeister bestechen"; the plate text of the bribe contact contact_BESTECHEN (ai_DungeonBribeListener) */
#define TXT_MN_KERKER_BESTECHEN_MENUE                                          \
  0x19b1 /* "$Y$Z$[Kerkermeister bestechen$]$2A$BWieviele %w wollt Ihr..." */
#define TXT_MN_KERKER_BESTECHEN_EVENT_MEISTER                                  \
  0x19b2 /* "$Y$Z$[Ein Gefangener ersucht Euch$]$N$B$8FF%1N3$9FF biete..." */
#define TXT_MN_KERKER_BESTECHEN_EVENT_ANTWORT                                  \
  0x19b3 /* "$Y$Z$[Kerkermeister bestechen$]$NGlück gehabt! $8FF%1N3$9..." */
#define TXT_MN_KERKER_BESTECHEN_KEIN_MEISTER                                   \
  0x19b5 /* "$Y$Z$[Pech gehabt$]$NLeider ist das Amt des Kerkermeister..." */
#define TXT_MN_KERKER_BESTECHEN_NOCH_NICHT                                     \
  0x19b6 /* "$Y$Z$[Kerkermeister bestechen$]$2A$BIhr habt $8FF%4N3$9FF..." */
#define TXT_MN_DIEBESGILDE_ENTFUEHRUNG_INFOZEILE                               \
  0x19b7 /* "Jemanden entführen"; the hover text of the contact_ENTFUEHREN plate (ai_KidnapContact -> ai_KidnapStart) */
#define TXT_MN_DIEBESGILDE_ENTFUEHRUNG_STADTUEBERSICHT                         \
  0x19b8 /* "$ZWählt das Opfer Eurer Entführung!" */
#define TXT_MN_DIEBESGILDE_ENTFUEHRUNG_MENUE                                   \
  0x19b9 /* "$Z$[Entführung durchführen$]$2A$BWollt Ihr versuchen, $8F..." */
#define TXT_MN_DIEBESGILDE_ENTFUEHRUNG_GEHT_NICHT                              \
  0x19ba /* "$2A$B$8FF%4N3$9FF sitzt bereits im Gefängnis!"; +1: the message ai_KidnapStart shows when the building already has a kidnap event */
#define TXT_MN_DIEBESGILDE_ENTFUEHRUNG_EVENT_SPIELERVERSUCH_GELUNGEN           \
  0x19bc /* "$Z$[Euer Entführungsversuch$]$N$B%E %3s ist es gelungen, ..." */
#define TXT_MN_DIEBESGILDE_ENTFUEHRUNG_EVENT_SPIELERVERSUCH_MISSLUNGEN         \
  0x19bd /* "$Z$[Euer Entführungsversuch$]$N$BBei dem Versuch, $8FF%4N..." */
#define TXT_MN_DIEBESGILDE_ENTFUEHRUNG_EVENT_NPCVERSUCH_GELUNGEN               \
  0x19be /* "$Z$[Eine unliebsame Überraschung$]$N$BBei Nacht und Nebel..." */
#define TXT_MN_DIEBESGILDE_ENTFUEHRUNG_EVENT_NPCVERSUCH_MISSLUNGEN             \
  0x19bf /* "$Z$[Jemand lauert Euch auf$]$N$BIn einer dunklen Gasse la..." */
#define TXT_MN_DIEBESGILDE_ENTFUEHRUNG_EVENT_ALLE_GELUNGEN                     \
  0x19c0 /* "$Z$[Entführung$]$N$B$8FF%1N3$9FF ist heuer entführt worden." */
#define TXT_MN_DIEBESGILDE_ENTFUEHRUNG_DIEB 0x19c1 /* "Dieb" */
#define TXT_MN_DIEBESGILDE_LOESEGELD_EVENT_SPIELER_IST_ENTFUEHRT               \
  0x19c2 /* "$Z$[Ihr seid entführt$]$N$BIhr seid nun seit %D entführt ..." */
#define TXT_MN_DIEBESGILDE_LOESEGELD_INFOZEILE                                 \
  0x19c3 /* "Lösegeld fordern"; the hover text of the contact_LOESEGELD plate (ai_KidnapContact -> ai_RansomWindow) */
#define TXT_MN_DIEBESGILDE_LOESEGELD_MENUE                                     \
  0x19c4 /* "$Z$[Lösegeld fordern$]$N$BIhr >beherbergt< $8FF%4N3$9FF n..." */
#define TXT_MN_DIEBESGILDE_LOESEGELD_RUECKMELDUNG_LOESEGELD_GEFORDERT          \
  0x19c5 /* "$BIhr fordert %T Lösegeld von $8FF%3N3$9FF..." */
#define TXT_MN_DIEBESGILDE_LOESEGELD_RUECKMELDUNG_LAUFEN_LASSEN                \
  0x19c6 /* "$BIhr laßt $8FF%4N3$9FF laufen..." */
#define TXT_MN_DIEBESGILDE_LOESEGELD_RUECKMELDUNG_GRINSEN                      \
  0x19c7 /* "$BIhr lehnt Euch zurück und verzieht Euer Gesicht zu eine..." */
#define TXT_MN_DIEBESGILDE_LOESEGELD_FEEDBACK                                  \
  0x19c8 /* "$2AIhr habt zur Zeit keinen Gefangenen..." */
#define TXT_MN_DIEBESGILDE_LOESEGELD_EVENT_LOESEGELD_ANFRAGE                   \
  0x19cb /* "$Z$[Man macht Euch ein Angebot$]$N$BEine Gestalt{r1,4} er..." */
#define TXT_MN_DIEBESGILDE_LOESEGELD_EVENT_ANTWORT_POSITIV                     \
  0x19d4 /* "$Z$[Die Antwort des Entführten$]$N$B$8FF%1N3$9FF geht auf..." */
#define TXT_MN_DIEBESGILDE_LOESEGELD_EVENT_ANTWORT_NEGATIV                     \
  0x19d5 /* "$Z$[Die Antwort des Entführten$]$N$B$8FF%1N3$9FF lacht Eu..." */
#define TXT_MN_DIEBESGILDE_LOESEGELD_EVENT_SPIELER_IST_FREI                    \
  0x19da /* "$Z$[Ihr seid frei$]$N$BNachdem Ihr erneut einen Schlag au..." */
#define TXT_MN_DIEBESGILDE_AUSRUESTUNG_UEBERSCHRIFT 0x19db /* "$[Ausrüsten$]" */
#define TXT_MN_DIEBESGILDE_AUSRUESTUNG_KEINE_WAFFE                             \
  0x19dd /* "Objekt stellt keine Waffe dar..." */
#define TXT_MN_DIEBESGILDE_AUSRUESTUNG_KEIN_LAGER                              \
  0x19de /* "Ihr besitzt noch keinen Lagerraum und so auch keine Mögli..." */
#define TXT_MN_DIEBESGILDE_AUSRUESTUNG_BEREITS_VORHANDEN                       \
  0x19df /* "Bereits eine Waffe vorhanden!" */
#define TXT_MN_DIEBESGILDE_AUSRUESTUNG_FALSCHE_WAFFE                           \
  0x19e0 /* "Diese Waffe ist für die Einheit nicht geeignet!" */
#define TXT_MN_DIEBESGILDE_EINBRUCH_INFOZEILE                                  \
  0x19e1 /* "Einbruch begehen"; the hover text of the contact_EINBRUCH plate of the thieves' guild hall (ai_ThievesGuildListener) */
#define TXT_MN_DIEBESGILDE_EINBRUCH_STADTUEBERSICHT                            \
  0x19e2 /* "$Z$[Wo wollt Ihr einbrechen?$]" */
#define TXT_MN_DIEBESGILDE_EINBRUCH_NIEMAND_SELEKTIERT                         \
  0x19e3 /* "$ZHierfür müßt Ihr mindestens einen Dieb auswählen...$N" */
#define TXT_MN_DIEBESGILDE_EINBRUCH_MENUE                                      \
  0x19e4 /* "$Z$[Einbruch durchführen$]$2A$BWollt Ihr versuchen, in $8..." */
#define TXT_MN_DIEBESGILDE_EINBRUCH_NICHT_MOEGLICH                             \
  0x19e5 /* "$Z$[Einbruch nicht möglich$]$2A$BDazu benötigt Ihr eine b..." */
#define TXT_MN_DIEBESGILDE_EINBRUCH_EVENT_SPIELERVERSUCH_GELUNGEN              \
  0x19e6 /* "$Z$[Euer Einbruchversuch$]$N$B%E %3S ist es gelungen, in ..." */
#define TXT_MN_DIEBESGILDE_EINBRUCH_EVENT_SPIELERVERSUCH_MISSLUNGEN            \
  0x19e7 /* "$Z$[Euer Einbruchversuch$]$N$BBei dem Versuch, in $8FF%2N..." */
#define TXT_MN_DIEBESGILDE_EINBRUCH_EVENT_OPFERVERSUCH_GELUNGEN                \
  0x19e8 /* "$Z$[Eine unliebsame Überraschung$]$N$BHinterhältige Gesta..." */
#define TXT_MN_DIEBESGILDE_EINBRUCH_EVENT_OPFERVERSUCH_MISSLUNGEN              \
  0x19e9 /* "$Z$[Glück gehabt$]$N$BDiebe versuchten in %E $4G einzubre..." */
#define TXT_MN_DIEBESGILDE_EINBRUCH_EVENT_ENTDECKT                             \
  0x19ea /* "$Z$[Verdammt!$]$NEuer Einbruch in %b %4G wurde durch die ..." */
#define TXT_MN_DIEBESGILDE_EINBRUCH_EVENT_ENTDECKT_STADTWACHE                  \
  0x19eb /* "$Z$[Gute Arbeit!$]$NEure Söldner konnten einen Einbruch i..." */
#define TXT_MN_DIEBESGILDE_EINBRUCH_NEW1                                       \
  0x19ec /* "Leider besitzt Ihr keinen Lagerraum und müßt einiges Dieb..." */
#define TXT_MN_DIEBESGILDE_ANGRIFF_STADTUEBERSICHT                             \
  0x19ed /* "$Z$[Gebäude angreifen!$]"; the prompt text the burglar-guild map picks (ai_OpenPickpocket, ai_AttackStart) pass to ai_MapPick */
#define TXT_MN_DIEBESGILDE_ANGRIFF_MENUE                                       \
  0x19ee /* "$Z$[Gebäude angreifen!$]$2A$BWollt Ihr versuchen, $8FF%2N..." */
#define TXT_MN_DIEBESGILDE_ANGRIFF_ZU_VIELE                                    \
  0x19ef /* "$Z$2AEs können nur maximal %i Einheiten angreifen!$N" */
#define TXT_MN_DIEBESGILDE_TDIEBSTAHL_MENUE                                    \
  0x19f0 /* "$Z$[Taschendiebstahl$]$2A$BWählt die Diebe aus, die Ihr a..." */
#define TXT_MN_DIEBESGILDE_TDIEBSTAHL_EVENT_OPFER                              \
  0x19f2 /* "$2A$Z$[Langfinger!$]$2AIhr werdet Opfer eines Taschendieb..." */
#define TXT_MN_DIEBESGILDE_TDIEBSTAHL_EVENT_OPFER_ABWEHR                       \
  0x19f3 /* "$2A$Z$[Langfinger!$]$2ADurch Eure Umsicht könnt Ihr verhi..." */
#define TXT_MN_DIEBESGILDE_TDIEBSTAHL_BEUTE                                    \
  0x19f4 /* "$Z$[Taschendiebstahl$]$2A$BEure Diebe kehren von ihrem Ru..." */
#define TXT_MN_DIEBESGILDE_SPIONAGE_INFOZEILE                                  \
  0x19f5 /* "Gebäude ausspionieren"; the hover text of the contact_GEBAEUDE_AUSSPIONIEREN plate (ai_ThievesGuildListener -> ai_EspionageStart) */
#define TXT_MN_DIEBESGILDE_SPIONAGE_STADTUEBERSICHT                            \
  0x19f6 /* "$ZWelches Gebäude wollt Ihr ausspionieren?" */
#define TXT_MN_DIEBESGILDE_SPIONAGE_MENUE                                      \
  0x19f7 /* "$Y$Z$[Gebäude ausspionieren$]$N$BWollt Ihr versuchen $8FF..." */
#define TXT_MN_DIEBESGILDE_SPIONAGE_EVENT_SPIELERVERSUCH_GELUNGEN              \
  0x19f8 /* "$Y$Z$[Gebäude ausspionieren$]$N$B%3N2 ist es gelungen Inf..." */
#define TXT_MN_DIEBESGILDE_SPIONAGE_MB_ZUVIEL                                  \
  0x19fa /* "Ihr habt bereits %i Gebäude ausgekundschaftet. Löscht ein..." */
#define TXT_MN_DIEBESGILDE_INFORMATIONEN_UEBERSCHRIFT                          \
  0x19fb /* "$Z$[Informationspergament$]$2A" */
#define TXT_MN_DIEBESGILDE_INFORMATIONEN_MENUE                                 \
  0x19fc /* "%ii $3>%2N3 %1G im %D $ABargeld im Wert von:$5T%T$AWaren ..." */
#define TXT_MN_RATHAUS_BUERGERRECHT_MENUE                                      \
  0x19fe /* "$Z$[Bürgerrecht erwerben$]$2A$B%1N1, wollt Ihr für %T das..." */
#define TXT_MN_RATHAUS_BUERGERRECHT_OK                                         \
  0x19ff /* "$A$Z$[Bürgerrecht$]$NIhr werdet benachrichtigt, ob Euer A..." */
#define TXT_MN_RATHAUS_BUERGERRECHT_GELD_FEHLT                                 \
  0x1a00 /* "$Z$[Bürgerrecht$]$N$ZLeider fehlt Euch etwas Geld ... wen..." */
#define TXT_MN_RATHAUS_BEWERBEN_MENUE                                          \
  0x1a01 /* "$ZAmtsbewerbung$N"; +1: ai_OfficeApplicationWindow's message when no office is open to the player; +2: ai_OfficeApplicationWindow's message when the player's AICHAR.level is below 2 (the slots 0x1a04 / 0x1a05 follow: 0x1a04 formats an office button); +5: ai_OfficeApplicationWindow's message when the offices open to the player all hold 4 applicants */
#define TXT_MN_RATHAUS_BEWERBEN_NEW1                                           \
  0x1a07 /* "$C$Z$[Auf %s - Amt bewerben$]" */
#define TXT_MN_RATHAUS_BEWERBEN_CMD0                                           \
  0x1a08 /* "Bewerben"; the apply button of ai_OfficeApplicantsWindow */
#define TXT_MN_RATHAUS_BEWERBEN_CMD1                                           \
  0x1a09 /* "Kammer"; the button of ai_OfficeApplicantsWindow that opens the office's column in the special-amount list */
#define TXT_MN_RATHAUS_BEWERBEN_CMD2                                           \
  0x1a0a /* "Info"; the button of ai_OfficeApplicantsWindow that opens the office's info (ai_AmountInfoWindow) */
#define TXT_MN_RATHAUS_BEWERBEN_NEW2                                           \
  0x1a0b /* "$C$ZFolgende Bewerber stellen sich zur Wahl:$N" */
#define TXT_MN_RATHAUS_BEWERBEN_NEW3 0x1a0c /* "Niemand" */
#define TXT_MN_RATHAUS_BEWERBEN_FEEDBACK                                       \
  0x1a0d /* "$ZAmtsbewerbung$N$ZViel Glück."; ai_OfficeApplicationWindow's message after a successful application */
#define TXT_MN_RATHAUS_STADTKASSE_INFOZEILE 0x1a0e /* "Stadtkasse einsehen" */
#define TXT_MN_RATHAUS_STADTKASSE_MENUE                                        \
  0x1a0f /* "$Z$[Stadtkasse$]$N$N$ZIn der Stadtkasse befinden sich %T." */
#define TXT_MN_LAGERHAUS_STADTINFOS_INFOZEILE                                  \
  0x1a10 /* "Handelsinformationen"; the plate text of the map table ob_KARTENTISCH (ai_MapTableContact) */
#define TXT_MN_LAGERHAUS_STADTINFOS_UEBERSCHRIFT                               \
  0x1a11 /* "$Z$[Handelsinformationen$]" */
#define TXT_MN_LAGERHAUS_STADTINFOS_MENUE                                      \
  0x1a14 /* "$Z$[%s$]$2A$LEinwohner:$R%i" */
#define TXT_MN_HEILBRUNNEN_EVENT                                               \
  0x1a18 /* "$Y$Z$[Heilbrunnen$]$2AAus %E %3G werdet Ihr benachrichtig..." */
#define TXT_MN_ZUNFTHAUS_GILDENKASSE_INFOZEILE 0x1a19 /* "Gildenkasse" */
#define TXT_MN_ZUNFTHAUS_GILDENKASSE_MENUE                                     \
  0x1a1a /* "$Z$[Gildenkasse$]$N$ZIn der Gildenkasse befinden sich %T.$N" */
#define TXT_MN_PERSONALBUCH_UEBERSCHRIFT 0x1a1d /* "$[Personalbuch$]" */
#define TXT_MN_PERSONALBUCH_OPTIONEN_PRAEMIE                                   \
  0x1a20 /* "%it[Jedem Arbeiter Prämie zahlen.]" */
#define TXT_MN_PERSONALBUCH_OPTIONEN_ENTLASSEN                                 \
  0x1a21 /* "%it[%1N4 entlassen!]" */
#define TXT_MN_PERSONALBUCH_OPTIONEN_SUCHEN                                    \
  0x1a22 /* "%it[Für %T nach %u %3s suchen]" */
#define TXT_MN_PERSONALBUCH_OPTIONEN_BEFOERDERN                                \
  0x1a25 /* "$A%it[%1N4 befördern!]" */
#define TXT_MN_PERSONALBUCH_OPTIONEN_BEFOERDERN_FEEDBACK_MAENNLICH             \
  0x1a28 /* "$AWollt Ihr %1N3 zum %s befördern?$ASein Lohn steigt dann..." */
#define TXT_MN_PERSONALBUCH_OPTIONEN_BEFOERDERN_FEEDBACK_WEIBLICH              \
  0x1a29 /* "$AWollt Ihr %1N3 zur %s befördern?$AIhr Lohn steigt dann ..." */
#define TXT_MN_PERSONALBUCH_STATISTIK 0x1a2a  /* "Lohnniveau" */
#define TXT_MN_PERSONALBUCH_BEHANDLUNG 0x1a2e /* "sehr lasch" */
#define TXT_MN_PERSONALBUCH_PRAEMIE                                            \
  0x1a34 /* "$Z$[Prämie zahlen$]$NWollt Ihr an Eure Untergebenen insge..." */
#define TXT_MN_PERSONALBUCH_PRAEMIE_FEEDBACK                                   \
  0x1a35 /* "$2AEure Arbeiter freuen sich über die Prämie und werden E..." */
#define TXT_MN_PERSONALBUCH_ENTLASSEN                                          \
  0x1a36 /* "$AWollt Ihr den Arbeiter wirklich entlassen?$N%ia[Ja, das..." */
#define TXT_MN_PERSONALBUCH_SEITE 0x1a37       /* "Seite" */
#define TXT_MN_PERSONALBUCH_QUARTALE 0x1a39    /* "Lehr~lings~jahre" */
#define TXT_MN_PERSONALBUCH_TRANSPORTER 0x1a3d /* "Schnell dorthin" */
#define TXT_MN_PERSONALBUCH_KEIN_GELD                                          \
  0x1a40 /* "$N$Z$[Arbeiter$]$NLeider besitzt Ihr nicht mehr genügend ..." */
#define TXT_MN_PERSONALBUCH_NIEMAND 0x1a42 /* "Niemand" */
#define TXT_MN_TRAINIEREN_INFOZEILE_KAMPF                                      \
  0x1a43 /* ">Kampf< trainieren lassen"; the hover text of the ob_ZIELSCHEIBE plate (its click opens ai_TrainingWindow) */
#define TXT_MN_TRAINIEREN_INFOZEILE_NACHT                                      \
  0x1a44 /* ">Nacht und Nebel< trainieren lassen"; the hover text of the ob_STROHPUPPE and contact_NACHT plates (both open ai_TrainingWindow) */
#define TXT_MN_TRAINIEREN_UEBERSCHRIFT                                         \
  0x1a46 /* "$Z$[Trainieren und heilen$]$N" */
#define TXT_MN_TRAINIEREN_TRAINIEREN 0x1a47 /* "trainiert" */
#define TXT_MN_TRAINIEREN_HEILEN 0x1a48     /* "heilt sich" */
#define TXT_MN_TRAINIEREN_NIEMAND_SELEKTIERT                                   \
  0x1a49 /* "$2AIhr müßt mindestens einen Eurer Untertanen anwählen!" */
#define TXT_MN_TRAINIEREN_ZUVIELE                                              \
  0x1a4a /* "$2AIhr trainiert bereits %i Eurer Untergebenen!$AMehr sin..." */
#define TXT_MN_WEINKELLER_INFOZEILE 0x1a4b /* "Geheimversteck" */
#define TXT_MN_WEINKELLER_MENUE 0x1a4c     /* "$Z$[Versteckes Geld$]" */
#define TXT_MN_GELIEBTE_INFOZEILE 0x1a4e   /* "Eure >Bekanntschaften<" */
#define TXT_MN_GELIEBTE_MENU                                                   \
  0x1a4f /* "$ZLeidenschaft und Verständnis könnt Ihr oft nur da erfah..." */
#define TXT_MN_GELIEBTE_KARTE 0x1a53 /* "$ZEine neue >Liaison< eingehen" */
#define TXT_MN_GELIEBTE_MB_SUCHEN                                              \
  0x1a55 /* "$Z$[Eine Mätresse$]$NWollt Ihr zu $8FF%3N3$9FF eine heiml..." */
#define TXT_MN_GELIEBTE_MB_CANCEL                                              \
  0x1a57 /* "$Z$[Eure Mätresse$]$NWollt Ihr die Liebschaft mit $8FF%3N..." */
#define TXT_MN_GELIEBTE_VERFEINDEN 0x1a5a /* "$Z$[Wählt ein Opfer$]" */
#define TXT_MN_GELIEBTE_BTN_CANCEL 0x1a5c /* "Liaison beenden" */
#define TXT_MN_GELIEBTE_BTN_ACTION 0x1a5d /* "Verfeinden" */
#define TXT_MN_STADTWACHE_NIEMAND_SELEKTIERT                                   \
  0x1a5e /* "$ZIhr müßt mindestens einen Söldner auswählen ...$N" */
#define TXT_MN_STADTWACHE_STREIFE_INFOZEILE                                    \
  0x1a67 /* "Streife"; the hover text of the contact_PATROL plate (ai_CityWatchListener); the wording is unknown */
#define TXT_MN_STADTWACHE_STREIFE_STADTUEBERSICHT                              \
  0x1a68 /* "$Z$[Wählt ein Gebäude aus!$]"; the prompt text of the city watch patrol map pick (ai_PatrolStart) */
#define TXT_MN_STADTWACHE_STREIFE_MENUE                                        \
  0x1a69 /* "$Z$[Streife$]$2AWollt Ihr Eure Söldner auf einen Wachgang..." */
#define TXT_MN_STADTWACHE_STREIFE_ENDE                                         \
  0x1a6a /* "$Z$[Streife$]$2AEure Söldner kommen von einem Wachgang zu..." */
#define TXT_MN_STADTWACHE_RAZZIA_STADTUEBERSICHT                               \
  0x1a6c /* "$Z$[Wählt ein Gebäude aus!$]"; the prompt text of the city watch raid map pick (ai_RaidStart) */
#define TXT_MN_STADTWACHE_RAZZIA_MENUE                                         \
  0x1a6d /* "$Z$[Razzia$]$2AWollt Ihr, daß Eure Söldner eine Razzia in..." */
#define TXT_MN_STADTWACHE_UMLAND_INFOZEILE                                     \
  0x1a6e /* "$Im Umland patrouillieren"; the hover text of the ob_WACHPLAN plate (ai_CityWatchListener); the wording is unknown */
#define TXT_MN_STADTWACHE_UMLAND_STADTUEBERSICHT                               \
  0x1a6f /* "$Z$[Wählt eine Route aus!$]"; the prompt text of the city watch plan map pick (ai_WatchPlanStart) */
#define TXT_MN_STADTWACHE_UMLAND_MENUE                                         \
  0x1a70 /* "$Z$[Umlandspatrouille$]$2AWollt Ihr, daß Eure Söldner im ..." */
#define TXT_MN_STADTWACHE_BETRIEBSPRUEFUNG_INFOZEILE                           \
  0x1a71 /* "Einen Betrieb überprüfen"; the hover text of the ob_ZOLLKASSE and ob_ZOLLKASSE_MIT_GEHEIMFACH plates (ai_CityWatchListener); the wording is unknown */
#define TXT_MN_STADTWACHE_BETRIEBSPRUEFUNG_STADTUEBERSICHT                     \
  0x1a72 /* "$Z$[Wählt ein Gebäude aus!$]"; the prompt text of the city watch arrest map pick (ai_ArrestStart -> ai_ArrestWindow); the wording is unknown */
#define TXT_MN_STADTWACHE_BETRIEBSPRUEFUNG_MENUE                               \
  0x1a73 /* "$Z$[Betriebsprüfung$]$2AWollt Ihr, daß Eure Söldner eine ..." */
#define TXT_MN_STADTWACHE_BETRIEBSPRUEFUNG_NUR_EINER                           \
  0x1a74 /* "$2A$Z$[Betriebsprüfung$]$2ABetriebsprüfungen werden nur v..." */
#define TXT_MN_STADTWACHE_BETRIEBSPRUEFUNG_MB_PRUEFER                          \
  0x1a75 /* "$Z$[Betriebsprüfung$]$2AIhr erhaltet %T von $8FF%3N3$9FF,..." */
#define TXT_MN_STADTWACHE_BETRIEBSPRUEFUNG_MB_PRUEFER_NIX                      \
  0x1a76 /* "$Z$[Betriebsprüfung$]$2AIn $8FF%2N3$9FF %G war nichts zu ..." */
#define TXT_MN_STADTWACHE_BETRIEBSPRUEFUNG_MB_BESITZER                         \
  0x1a77 /* "$Z$[Eine Betriebsprüfung$]$2A$8FF%1N3$9FF überprüft %E %4..." */
#define TXT_MN_STADTWACHE_BETRIEBSPRUEFUNG_MB_BESITZER_NIX                     \
  0x1a78 /* "$Z$[Eine Betriebsprüfung$]$2A$8FF%1N3$9FF überprüft %E %4..." */
#define TXT_MN_RAEUBER_NIEMAND_SELEKTIERT                                      \
  0x1a79 /* "$ZIhr müßt mindestens einen Räuber auswählen ...$N" */
#define TXT_MN_RAEUBER_RAUBZUG_INFOZEILE                                       \
  0x1a82 /* "Raubüberfall"; the hover text of the contact_RAUBUEBERFALL plate (its click opens ai_OpenRaid) */
#define TXT_MN_RAEUBER_RAUBZUG_STADTUEBERSICHT                                 \
  0x1a83 /* "$ZWelches Gebäude wollt Ihr ausrauben?" */
#define TXT_MN_RAEUBER_RAUBZUG_MENUE                                           \
  0x1a84 /* "$Z$[Raubüberfall$]$2A$BWollt Ihr Eure Räuber auf einen lo..." */
#define TXT_MN_RAEUBER_RAUBZUG_EVENT_GELUNGEN                                  \
  0x1a85 /* "$Z$[Raubüberfall$]$N$BEuren Räubern ist es gelungen, $8FF..." */
#define TXT_MN_RAEUBER_RAUBZUG_EVENT_OPFERVERSUCH_GELUNGEN                     \
  0x1a86 /* "$Z$[Eine unliebsame Überraschung$]$N$BRäuber sind am hell..." */
#define TXT_MN_RAEUBER_SCHUTZGELD_NICHT_MOEGLICH                               \
  0x1a89 /* "$Z$[Schutzgelderpressung$]$2A$B$8FF%2N3$9FF %1G wird bere..." */
#define TXT_MN_RAEUBER_SCHUTZGELD_STADTUEBERSICHT                              \
  0x1a8a /* "$Z$[Wählt ein Gebäude aus!$]"; the pick prompt ai_OpenBribe hands to ai_MapPick for the bribe */
#define TXT_MN_RAEUBER_SCHUTZGELD_MENUE                                        \
  0x1a8b /* "$Z$[Schutzgelderpressung$]$2A$BWollt Ihr, daß Eure Räuber..." */
#define TXT_MN_RAEUBER_SCHUTZGELD_MSGS                                         \
  0x1a8c /* "$Z$[Schutzgeldangebot$]$2A$B$8FF%1N3%9FF bietet Euch für ..." */
#define TXT_MN_RAEUBER_SCHUTZGELD_EVENT                                        \
  0x1a92 /* "$Z$[Schutzgelderpressung$]$2A$B$8FF%2N3$9FF %1G wird durc..." */
#define TXT_MN_RAEUBER_TRANSPORTER_UEBERFALL_STADTUEBERSICHT                   \
  0x1a94 /* "$ZWelche Route wollt Ihr >belauern<?"; the pick prompt ai_BreakInWindow hands to ai_MapPick for the burglar-guild break-in */
#define TXT_MN_RAEUBER_TRANSPORTER_UEBERFALL_MENUE                             \
  0x1a95 /* "$Z$[Transporter überfallen$]$2A$BWollt Ihr, daß Eure Räub..." */
#define TXT_CHILDREN_MENU 0x1a96 /* "Berufsausbildung" */
#define TXT_CHILDREN_TRAINING_START                                            \
  0x1a9a /* "$A$ZWählt einen Beruf für %s %1N1. Die Ausbildung wird %T..." */
#define TXT_CHILDREN_TRAINING_STATUS                                           \
  0x1a9b /* "$LDie Berufsausbildung von %1N1 dauert an." */
#define TXT_CHILDREN_STUDY_START                                               \
  0x1a9d /* "$ZIhr könnt %s %1N1 nun für %i Jahre auf eine Universität..." */
#define TXT_CHILDREN_STUDY_STATUS                                              \
  0x1a9e /* "$LDas Studium von %1N1 dauert noch an." */
#define TXT_CHILDREN_REPLACE 0x1aa0 /* "Euren Sohn" */
#define TXT_CUT_PACHT                                                          \
  0x1aa2 /* "$C$ZAm heutigen Tage soll ein neuer Pächter für %b %4G ge..." */
#define TXT_CUT_PACHT_MENU 0x1aa6 /* "Mein Gebot:%m %w$N$L%ia[Mitbieten]$A" */
#define TXT_CUT_HEIRAT                                                         \
  0x1aa9 /* "$C$ZWerte Anwesende!$AWir haben uns hier zusammengefunden..." */
#define TXT_CUT_GEBURT 0x1aae /* "$ZWie soll Euer Sohn heißen?" */
#define TXT_CUT_PLEITE                                                         \
  0x1ab1 /* "$N%1N1, Ihr seid hoffnungslos überschuldet und müßt den R..." */
#define TXT_CUT_TOD 0x1ab2 /* "$ZIhr seid tot, wählt einen Nachfolger!" */
#define TXT_M0_SPIELERANZAHL                                                   \
  0x1ab5 /* "$Y$Z$[Spieleranzahl$]$N$BIhr könnt mit 2 bis 8 Spielern s..." */
#define TXT_M0_STADT 0x1abb /* "$ZWählt die Stadt, in der Ihr spielen wollt!" */
#define TXT_M0_DIFFICULTY                                                      \
  0x1abf /* "$Z$[Schwierigkeitsgrad$]$N$ZBitte wählt nun wie leicht od..." */
#define TXT_M0_HISTORIE                                                        \
  0x1ac0 /* "$Z$[Historische Nachrichten$]$N$BJetzt könnt Ihr wählen, ..." */
#define TXT_M0_HISTORIE_MODUS 0x1ac2 /* "Tatsächliche Geschichtsschreibung" */
#define TXT_M0_AUFTRAEGE                                                       \
  0x1ac5 /* "$Z$[Eure Aufträge$]$N$BIhr könnt Euch nun entscheiden, ob..." */
#define TXT_M0_AUFTRAEGE_MODUS 0x1ac7 /* "Freies Spiel" */
#define TXT_M0_AUFTRAEGE_NEW1 0x1ace  /* "$Z$[Wählt einen Auftrag$]" */
#define TXT_M0_PERSOENLICH_VORNAME                                             \
  0x1acf /* "$C$Z$[Euer Charakter$]$NGebt nun den Vornamen an, unter d..." */
#define TXT_M0_PERSOENLICH_VORNAME_SUB0 0x1ad2 /* "Vorname" */
#define TXT_M0_PERSOENLICH_VORNAME_SUB1 0x1ad3 /* "Nachname" */
#define TXT_M0_PERSOENLICH_GESCHLECHT                                          \
  0x1ad4                                 /* "$ZGebt nun Euer Geschlecht an!" */
#define TXT_M0_PERSOENLICH_GLAUBE 0x1ad7 /* "$ZWas ist Euer Glaube?$A" */
#define TXT_M0_PERSOENLICH_WAPPEN 0x1adb /* "$ZWählt nun Eure Farben!$A" */
#define TXT_M0_PERSOENLICH_CHARAKTER                                           \
  0x1adf /* "$Z$[Wählt Eure Vorfahren!$]$N$BIhr könnt nun wählen, wer ..." */
#define TXT_M0_PERSOENLICH_CHARAKTER_TALENTE 0x1ae2   /* "$Z$[Eure Talente$]" */
#define TXT_M0_PERSOENLICH_CHARAKTER_INFOZEILE 0x1ae6 /* "$ZWählt %E %4s!" */
#define TXT_M0_PERSOENLICH_CHARAKTER_LISTE_VORFAHREN                           \
  0x1aea /* "Großvater väterlicherseits" */
#define TXT_M0_PERSOENLICH_CHARAKTER_LISTE_BERUFSGRUPPEN                       \
  0x1af0 /* "Dieb"; the nine template model names main_ChooseFamily places (the family figure k) */
#define TXT_M0_PERSOENLICH_CHARAKTER_WARTEN                                    \
  0x1af9 /* "$2A$ZBitte warten...$AStammbaum wird erzeugt." */
#define TXT_M0_PERSOENLICH_BERUF 0x1afa  /* "$Z$[Wählt nun Euren Beruf$]" */
#define TXT_M3_LV1_MAGNAT 0x1b01         /* "Werdet Magnat!" */
#define TXT_M3_LV1_BERUF 0x1b04          /* "Macht Karriere!" */
#define TXT_M3_LV1_TITEL 0x1b07          /* "Werdet adelig!" */
#define TXT_M3_LV1_TALENTE 0x1b0a        /* "Werdet Gelehrter!" */
#define TXT_M3_LV2_VERMOEGEN 0x1b0d      /* "Werdet reich!" */
#define TXT_M3_LV2_MAGNAT 0x1b10         /* "Werdet Magnat!" */
#define TXT_M3_LV2_BERUF 0x1b13          /* "Macht Karriere!" */
#define TXT_M3_LV2_BAUHERR 0x1b16        /* "Werdet Bauherr!" */
#define TXT_M3_LV2_TALENTE 0x1b19        /* "Werdet Universal-Gelehrter!" */
#define TXT_M3_LV2_TITEL 0x1b1c          /* "Werdet adelig!" */
#define TXT_M3_LV2_ERPRESSUNG 0x1b1f     /* "Werdet Erpresser!" */
#define TXT_M3_LV2_EXPANSION 0x1b22      /* "Expandiert!" */
#define TXT_M3_LV3_VERMOEGEN 0x1b25      /* "Werdet reich!" */
#define TXT_M3_LV3_MAGNAT 0x1b28         /* "Werdet Magnat!" */
#define TXT_M3_LV3_AMT_RICHTER 0x1b2b    /* "Sprecht Recht!" */
#define TXT_M3_LV3_AMT_KAEMMERER 0x1b2e  /* "Organisiert die Finanzen!" */
#define TXT_M3_LV3_AMT_PRAEFEKT 0x1b31   /* "Werdet Polizist!" */
#define TXT_M3_LV3_AMT_INQUISITOR 0x1b34 /* "Werdet Inquisitor!" */
#define TXT_M3_LV3_VERURTEILUNG 0x1b37   /* "Werdet Hobby-Ankläger!" */
#define TXT_M3_LV3_DUESTER 0x1b3a   /* "Fröhnt Euren düst'ren Passionen!" */
#define TXT_M3_LV4_VERMOEGEN 0x1b3d /* "Werdet reich!" */
#define TXT_M3_LV4_MAGNAT 0x1b40    /* "Werdet Magnat!" */
#define TXT_M3_LV4_TITEL 0x1b46     /* "Werdet adelig!" */
#define TXT_M3_LV4_DUESTER 0x1b49   /* "Frönt Euren düst'ren Passionen!" */
#define TXT_M3_LV4_RAEUBER 0x1b4c   /* "Werdet Räuber!" */
#define TXT_M3_LV4_HAENDLER 0x1b4f  /* "Werdet Fernhändler!" */
#define TXT_M3_LV4_MILITAER 0x1b52  /* "Löscht Ungeziefer aus!" */
#define TXT_M3_LV4_TALENTE 0x1b55   /* "Werdet Universalgenie!" */
#define TXT_M3_LV5_GELD 0x1b58      /* "Werdet reich!" */
#define TXT_M3_LV5_GELD_2 0x1b5b    /* "Hortet Bargeld!" */
#define TXT_M3_LV5_MAGNAT 0x1b5e    /* "Werdet Magnat!" */
#define TXT_M3_LV5_TITEL_WOHNSITZ 0x1b61 /* "Werdet adelig!" */
#define TXT_M3_LV5_AMT_HOFRAT 0x1b64     /* "Werdet Landes-Politiker!" */
#define TXT_M3_LV5_AMT_ERZBISCHOF 0x1b67 /* "Werdet Kirchenfürst!" */
#define TXT_M3_LV5_DUESTER 0x1b6a        /* "Frönt Euren düst'ren Passionen!" */
#define TXT_M3_LV5_RAEUBER 0x1b6d        /* "Werdet Räuber!" */
#define TXT_M3_LV5_MONOPOL 0x1b70        /* "Werdet Monopolist!" */
#define TXT_M3_LV5_MILITAER 0x1b73     /* "Errichtet die Söldnerherrschaft!" */
#define TXT_M3_LV5_HEIRAT 0x1b76       /* "Werdet Heiratsschwindler!" */
#define TXT_M3_LV5_GLAUBE 0x1b79       /* "Bekehrt das Volk!" */
#define TXT_M4_MONOPOL_HANDWERK 0x1b7f /* "Beherrscht das Handwerk!" */
#define TXT_M4_MONOPOL_UMLAND 0x1b82   /* "Beherrscht das Umland!" */
#define TXT_M4_ANARCHIE 0x1b85         /* "Sorgt für Anarchie!" */
#define TXT_M4_EXITUS 0x1b88           /* "Richtet die Stadt zugrunde!" */
#define TXT_M4_GROSSGRUNDBESITZER 0x1b8b /* "Werdet Großgrundbesitzer!" */
#define TXT_M4_STRAFGESETZE 0x1b8e       /* "Sorgt für Chaos!" */
#define TXT_M4_GEGNER_GEBAEUDE 0x1b91    /* "Entledigt Euch Eurer Gegner!" */
#define TXT_M5_MASTER                                                          \
  0x1b94 /* "$N$Z$[Euer Auftrag$]$N%1N2, Ihr habt euren Auftrag erfolg..." */
#define TXT_M5_SLAVE                                                           \
  0x1b97 /* "$N$Z$[%2N2 Auftrag$]$N%1N3 hat den Auftrag erfolgreich ab..." */
#define TXT_M5_SPIEL_ENDE 0x1b98 /* "Neuen Auftrag annehmen" */
#define TXT_MISSION_END_ALLGEMEIN                                              \
  0x1b9b /* "$A$ZGrosse Ereignisse$Awerfen ihre Schatten voraus!$N" */
#define TXT_MISSION_END_AUFTRAEGE                                              \
  0x1b9f /* "$Z$[Eure Aufträge$]$N$BIhr könnt Euch nun entscheiden, ob..." */
#define TXT_MISSION_END_ZEITLIMIT                                              \
  0x1ba0 /* "$Y$Z$[Ganz herzliche Gratulation!$]$N$LEin Bote überbring..." */
#define TXT_NEV_DORTHIN                                                        \
  0x1ba1 /* "%ia[Schnell dorthin!]$A%in[Danke für die Information.]" */
#define TXT_NEV_DANKE 0x1ba2    /* "%in[Danke für die Information.]" */
#define TXT_NEV_WEITER 0x1ba3   /* "%ia[Weiter]" */
#define TXT_NEV_LOESCHEN 0x1ba6 /* "%ia[Löschen]" */
#define TXT_NEV_GOD_MODE 0x1ba7 /* "$3T%ia[haben wollen]" */
#define TXT_NEV_HEXEREI 0x1ba8  /* "%in[Nein, das ist doch alles Hexerei]$A" */
#define TXT_NEV_GESETZESAENDERUNG 0x1ba9 /* "$A$Z$[Gesetzesänderung$]$N" */
#define TXT_NEV_ARBEITER_PLUS                                                  \
  0x1bab /* "$N$Z$[Ein neuer Arbeiter kommt!$]$NFür %T Handgeld habt I..." */
#define TXT_NEV_ARBEITER_MINUS                                                 \
  0x1bac /* "$N$Z$[Ein Arbeiter kündigt!$]$N%1N4 hat heuer in %E %3G a..." */
#define TXT_NEV_ARBEITER_UNFALL                                                \
  0x1bae /* "$N$Z$[Ein Arbeiter hat sich verletzt!$]$N%1N4 aus %E %3G ..." */
#define TXT_NEV_ARBEITER_UNFALL_GEHT                                           \
  0x1baf /* "$N$Z$[Ein Arbeiter hat sich schwer verletzt!$]$N%1N4 aus ..." */
#define TXT_NEV_ARBEITER_UNFALL_TOD                                            \
  0x1bb0 /* "$N$Z$[Ein Arbeiter stirbt!$]$N%1N4 aus %E %3G ist heuer b..." */
#define TXT_NEV_MEISTER_PLUS                                                   \
  0x1bb1 /* "$N$Z$[Ein neuer Meister kommt!$]$NFür %T Handgeld habt Ih..." */
#define TXT_NEV_PRODUKTION_ROHSTOFF_FEHLT                                      \
  0x1bb2 /* "$A$Z$[Euch fehlen Rohstoffe!$]$NIn %E %3G mangelt es an R..." */
#define TXT_NEV_PRODUKTION_LAGERSLOT_VOLL                                      \
  0x1bb3 /* "$A$Z$[Euer Lager ist voll!$]$NIn %E %3G ist die Lagerkapa..." */
#define TXT_NEV_PRODUKTION_KEIN_SLOT_FREI                                      \
  0x1bb4 /* "$A$Z$[Euer Lager ist voll!$]$NIn %E %3G ist für folgende ..." */
#define TXT_NEV_VORKOMMEN_ERSCHOEPFT                                           \
  0x1bb7 /* "$N$Z$[Ein Rohstoff-Vorkommen ist ausgebeutet!$]$NDas >%1s..." */
#define TXT_NEV_VORKOMMEN_GEFUNDEN                                             \
  0x1bb8 /* "$N$Z$[Ein Rohstoff-Vorkommen wurde entdeckt!$]$NDas neue ..." */
#define TXT_NEV_ARBEITER_DIEBSTAHL                                             \
  0x1bb9 /* "$A$Z$[Ihr wurdet bestohlen!$]$NEin Angestellter hat aus U..." */
#define TXT_NEV_LAGER_SLOT                                                     \
  0x1bba /* "$N$Z$[Lager$]$NDer Ausbau des Lagers in %E %3G ist abgesc..." */
#define TXT_NEV_LAGER_KAPAZITAET                                               \
  0x1bbb /* "$N$Z$[Lager$]$NDie Erhöhung der Lagerkapazität in %E %3G ..." */
#define TXT_NEV_LAGER_MEISTER                                                  \
  0x1bbc /* "$N$Z$[Lager$]$N%1N4 läßt in %E %3G einen neuen Lagerslot ..." */
#define TXT_NEV_PROZESS_NACHRICHT_KLAGE_ABGE                                   \
  0x1bbe /* "$A$ZEure Klage vor Gericht!$NLeider wurde Eure Anklage ge..." */
#define TXT_NEV_PROZESS_NACHRICHT_KLAGE_AUFG                                   \
  0x1bbf /* "$Y$ZEure Klage vor Gericht!$NEure Anklage gegen $8FF%4N3$..." */
#define TXT_NEV_PROZESS_NACHRICHT_AN_OPFER                                     \
  0x1bc0 /* "$Y$ZIhr seid vor Gericht angeklagt!$N$8FF%1N3$9FF hat Euc..." */
#define TXT_NEV_PROZESS_NACHRICHT_AN_BEISITZER                                 \
  0x1bc1 /* "$Y$ZIhr seid Beisitzer vor Gericht!$N$8FF%1N3$9FF hat $8F..." */
#define TXT_NEV_PROZESS_NACHRICHT_AN_RICHTER                                   \
  0x1bc2 /* "$Y$ZIhr habt einen Gerichtstermin!$N$8FF%1N3$9FF hat $8FF..." */
#define TXT_NEV_TRAINING_ABGESCHLOSSEN                                         \
  0x1bc8 /* "$N$Z$[Training$]$NDas Training von %3N2 aus %E %3G ist ab..." */
#define TXT_NEW_WIRKUNG_VERLOREN                                               \
  0x1bc9 /* "$N$Z$[Inventarbeutel$]$NEin von Euch benutzer Gegenstand ..." */
#define TXT_NEV_WAFFE_WEG                                                      \
  0x1bca /* "$N$Z$[Waffenverschleiß$]$N%B %1s von %3N2 aus %E %3G ist ..." */
#define TXT_NEV_STADTENTWICKLUNG_ARBEITERUNTERKUENFTE_KLEINES_PROBLEM          \
  0x1bf5 /* "$2A$Z$[Die Stadtentwicklung$]$N$BDer Stadtrat, insbesonde..." */
#define TXT_NEV_STADTENTWICKLUNG_ARBEITSLOSIGKEIT_KLEINES_PROBLEM              \
  0x1bfb /* "$2A$Z$[Die Stadtentwicklung$]$N$BDer Stadtrat, aber auch ..." */
#define TXT_NEV_STADTENTWICKLUNG_STEUERN_KLEINES_PROBLEM                       \
  0x1c01 /* "$2A$Z$[Die Stadtentwicklung$]$N$BDer Stadtrat, namentlich..." */
#define TXT_NEV_STADTENTWICKLUNG_KRIMINATITAET_KLEINES_PROBLEM                 \
  0x1c07 /* "$2A$Z$[Die Stadtentwicklung$]$N$BDer Richter und die Eign..." */
#define TXT_NEV_STADTENTWICKLUNG_WACHSTUM_POSITIV                              \
  0x1c0d /* "$2A$Z$[Unsere Stadt gedeiht!$]$N$B%s, %s, %s und %s. Insg..." */
#define TXT_NEV_STADTENTWICKLUNG_WACHSTUM_NEGATIV                              \
  0x1c0f /* "$2A$Z$[Unsere Stadt leidet!$]$N$B%s, %s, %s und %s. Insge..." */
#define TXT_NEV_STADTENTWICKLUNG_WACHSTUM_SUBSTITUTION_POSITIV                 \
  0x1c11 /* "Es sind ausreichend Unterkünfte für Arbeiter da" */
#define TXT_NEV_STADTENTWICKLUNG_WACHSTUM_SUBSTITUTION_NEGATIV                 \
  0x1c15 /* "Es sind zu wenig Unterkünfte für Arbeiter da" */
#define TXT_NEV_BEFOERDERUNG_AMT                                               \
  0x1c19 /* "$2A$Z$[Amtseinsetzung$]$N$B$8FF%1N2$9FF%s wurde mit sofor..." */
#define TXT_NEV_BEFOERDERUNG_AMT_BISHER 0x1c1a /* ", bisher >%s<," */
#define TXT_NEV_BEFOERDERUNG_BERUF                                             \
  0x1c1f /* "$2A$Z$[Verleihung eines Berufs-Grades$]$N$B$8FF%1N2$9FF, ..." */
#define TXT_NEV_RAUSWURF_AMT                                                   \
  0x1c21 /* "$2A$Z$[Verlust eines Amtes$]$N$B$8FF%1N3$9FF wurde mit so..." */
#define TXT_NEV_SPIELER_UPGRADE_NEUBAU                                         \
  0x1c27 /* "$N$Z$[Euer Gebäude ist fertig!$]$N%E %1G ist soeben ferti..." */
#define TXT_NEV_SPIELER_UPGRADE_GEBAEUDE_INNENOBJEKT_UPGRADE                   \
  0x1c2b /* "$N$Z$[Eine Innen-Erweiterung ist fertig!$]$N%3E %3G wurde..." */
#define TXT_NEV_SPIELER_UPGRADE_GEBAEUDE_AUSSENOBJEKT_UPGRADE                  \
  0x1c2d /* "$N$Z$[Eine Aussen-Erweiterung ist fertig!$]$N%3E %3G wurd..." */
#define TXT_NEV_WOHNSITZ_FERTIG                                                \
  0x1c2f /* "$Z$[Euer neuer Wohnsitz$]$2AHerzlichen Glückwunsch! Der N..." */
#define TXT_NEV_GEGNER_UPGRADE_NEUBAU                                          \
  0x1c30 /* "$2A$Z$[Ein Gebäude wurde errichtet$]$N$8FF%1N3$9FF hat %4..." */
#define TXT_NEV_GEGNER_UPGRADE_GEBAEUDE_AUFSTUFEN                              \
  0x1c32 /* "$N$Z$[Ein Gebäude wurde aufgewertet$]$N$8FF%1N3$9FF hat e..." */
#define TXT_NEV_TRANSPORT_ISTSIND 0x1c39 /* "ist" */
#define TXT_NEV_TRANSPORT_FERNHANDEL_FREMDE_STADT                              \
  0x1c3b /* "$2A$Z$[Eine entfernte Stadt ist erreicht!$]$N%i Karren %s..." */
#define TXT_NEV_TRANSPORT_FERNHANDEL_ZU_HAUSE                                  \
  0x1c3d /* "$A$Z$[Ein Fernhandelstransport ist heimgekehrt!$]$N$B%i K..." */
#define TXT_NEV_TRANSPORT_UMLAND_AUSSENLOCATION                                \
  0x1c3f /* "$A$Z$[Transport ins Umland!$]$N$B%i Karren %s in $8FF%2N3..." */
#define TXT_NEV_TRANSPORT_UMLAND_ZU_HAUSE                                      \
  0x1c41 /* "$A$Z$[Transport ins Umland!$]$N$B%i Karren %s aus %b %3G ..." */
#define TXT_NEV_TRANSPORT_STADTLOCATION                                        \
  0x1c43 /* "$2A$Z$[Transport$]$NEuer Transport ist auf dem Marktplatz..." */
#define TXT_NEV_TRANSPORT_ANKUNFT                                              \
  0x1c44 /* "$2A$Z$[Transport$]$NEuer Transport ist in %b %3G angekomm..." */
#define TXT_NEV_TRANSPORT_PANNE                                                \
  0x1c45 /* "$2A$Z$[Transport$]$NEuer Transport hatte eine Panne!$N" */
#define TXT_NEV_TRANSPORT_ZERSTOERT                                            \
  0x1c46 /* "$N$Z$[Transport$]$NWegen seines schlechten Zustandes ist ..." */
#define TXT_NEV_KARREN_REPARATUR_FERTIG                                        \
  0x1c49 /* "$2A$Z$[Reparatur$]$NDie Reparatur %E %2s ist abgeschlossen." */
#define TXT_NEV_ERBE                                                           \
  0x1c4a /* "$2A$Z$[Erbschaft$]$N$8FF%1N3$9FF ist von uns geschieden.$..." */
#define TXT_NEV_DYNASTIE_TOD                                                   \
  0x1c4d /* "$2A$Z$[Dynastie$]$NDie Dynastie von $8FF%1N3$9FF ist heue..." */
#define TXT_NEV_DYNASTIE_MITGLIED_TOD                                          \
  0x1c4e /* "$2A$Z$[Ein Verwandter ist verstorben$]$NHeuer ist $8FF%1N..." */
#define TXT_NEV_TOD_NET                                                        \
  0x1c4f /* "$A$Z$[Kein Nachfolger$]$N%1N1, ihr seid Tod und habt kein..." */
#define TXT_NEV_PERSONAL_TOD                                                   \
  0x1c51 /* "$2A$Z$[Ein Angestellter ist verstorben$]$NAus %E %3G erre..." */
#define TXT_NEV_GEBAEUDE_ZERSTOERT                                             \
  0x1c52 /* "$2A$Z$[Wie schade...$]$N$8FF%2N3$9FF %1G wurde dem Erdbod..." */
#define TXT_NEV_KAMPF_UEBERFALL_KEINE_SOELDNER_OPFER                           \
  0x1c54 /* "$[Überfall$]$NSchurken überfallen %E %4G.$ADa Euch keine ..." */
#define TXT_NEV_KAMPF_UEBERFALL_KEINE_SOELDNER_TAETER                          \
  0x1c55 /* "$[Überfall$]$NEure Räuber überfallen $8FF%2N3$9FF %1G und..." */
#define TXT_NEV_KAMPF_TARNUNG                                                  \
  0x1c56 /* "$[Überfall$]$NSchurken überfallen %E %4G.$ADank Eurer Tar..." */
#define TXT_OPTIONEN_UEBERSCHRIFT 0x1c57    /* "$Z$[Spiel laden$]" */
#define TXT_OPTIONEN_MENUE_LOAD 0x1c5c      /* "Spiel laden" */
#define TXT_OPTIONEN_MENUE_SAVE 0x1c5d      /* "Spiel speichern" */
#define TXT_OPTIONEN_MENUE_GAME 0x1c5e      /* "Spieloptionen" */
#define TXT_OPTIONEN_MENUE_GFX 0x1c5f       /* "Grafikoptionen" */
#define TXT_OPTIONEN_MENUE_SFX 0x1c60       /* "Soundoptionen" */
#define TXT_OPTIONEN_MENUE_EXIT 0x1c61      /* "Spiel beenden" */
#define TXT_OPTIONEN_MENUE_ZURUECK 0x1c62   /* "Zurück zum Spiel" */
#define TXT_OPTIONEN_MENUE_NEW 0x1c63       /* "Neues Spiel" */
#define TXT_OPTIONEN_MENUE_NETWORK 0x1c64   /* "Netzwerk" */
#define TXT_OPTIONEN_MENUE_CREDITS 0x1c65   /* "Credits" */
#define TXT_OPTIONEN_MENUE_PROG_EXIT 0x1c66 /* "Spiel verlassen" */
#define TXT_OPTIONEN_GFX 0x1c67             /* "Bildschirmauflösung" */
#define TXT_OPTIONEN_STUFEN 0x1c70          /* "niedrig" */
#define TXT_OPTIONEN_STUFEN_RES 0x1c73      /* "800x600" */
#define TXT_OPTIONEN_STUFEN_PANEL 0x1c76    /* "auto" */
#define TXT_OPTIONEN_STUFEN_AN_AUS 0x1c7b   /* "aus" */
#define TXT_OPTIONEN_STUFEN_SPEED_IN_GAME                                      \
  0x1c82 /* "Spielgeschwindigkeit: Sehr langsam" */
#define TXT_OPTIONEN_STUFEN_FREQ 0x1c87          /* "sehr selten" */
#define TXT_OPTIONEN_STUFEN_SCHWIERIGKEIT 0x1c8c /* "sehr leicht" */
#define TXT_OPTIONEN_SFX 0x1c91                  /* "Lautstärke" */
#define TXT_OPTIONEN_GAME 0x1c96                 /* "Spielgeschwindigkeit" */
#define TXT_OPTIONEN_BUTTONS 0x1ca2              /* "Übernehmen" */
#define TXT_OPTIONEN_VERLASSEN                                                 \
  0x1ca4 /* "$2A$ZWollt Ihr das Spiel wirklich verlassen?$N$L%ia[Ja]$A..." */
#define TXT_OPTIONEN_NETZWERK_MENUE 0x1ca5 /* "$Z$[Multiplayer$]$3A$B" */
#define TXT_OPTIONEN_NETZWERK_KEIN_SERVER                                      \
  0x1cab /* "$2AKonnte Server nicht starten!" */
#define TXT_OPTIONEN_NETZWERK_WARTEN 0x1cad /* "$CWarte auf andere Spieler$A" */
#define TXT_OPTIONEN_NETZWERK_JOINEN 0x1cae /* "$Z$[Multiplayer$]" */
#define TXT_OPTIONEN_NETZWERK_SUCHE_SERVER                                     \
  0x1cb1 /* "$3ASuche nach Servern..." */
#define TXT_OPTIONEN_NETZWERK_STATUS_SYNC                                      \
  0x1cb2 /* "Netzwerksynchronisation..." */
#define TXT_OPTIONEN_NETZWERK_STATUS_WAIT                                      \
  0x1cb3 /* "Warte auf andere Spieler..."; the status text while the scene party's members answer (cm_RunSceneParty; a guess from the use) */
#define TXT_OPTIONEN_NETZWERK_STATUS_SEND 0x1cb4 /* "Versende Stadtdaten..." */
#define TXT_OPTIONEN_NETZWERK_STATUS_RECIEVE                                   \
  0x1cb5                                         /* "Empfange Stadtdaten..." */
#define TXT_OPTIONEN_NETZWERK_STATUS_INIT 0x1cb6 /* "Initialisiere Stadt..." */
#define TXT_OPTIONEN_NETZWERK_STATUS_INIT_LOCAL                                \
  0x1cb7 /* "Initialisiere lokale Daten..." */
#define TXT_OPTIONEN_NETZWERK_STATUS_WAIT_CLIENTS                              \
  0x1cb8 /* "Warte auf das Verbinden der Mitspieler..." */
#define TXT_OPTIONEN_NETZWERK_STATUS_NO_SAVE                                   \
  0x1cb9 /* "Netzwerksave nicht möglich..." */
#define TXT_OPTIONEN_NETZWERK_STATUS_SERVER_ONLY                               \
  0x1cba /* "Netzwerksave ist nur beim Server möglich..." */
#define TXT_OPTIONEN_NETZWERK_STATUS_SAVE 0x1cbb /* "Speichere Spielstand..." */
#define TXT_OPTIONEN_NETZWERK_GAME_INFO                                        \
  0x1cbc /* "Server:$2T%s$AStadtname:$2T%s$ASpieleranzahl:$2T%i" */
#define TXT_OPTIONEN_NETZWERK_BUTTON_CONNECT 0x1cbd /* "Verbinden" */
#define TXT_OPTIONEN_NETZWERK_BUTTON_REFRESH 0x1cbe /* "Aktualisieren" */
#define TXT_OPTIONEN_NETZWERK_BUTTON_DIRECT 0x1cbf  /* "Direkt verbinden" */
#define TXT_OPTIONEN_NETZWERK_CHAT_BUTTON 0x1cc2    /* "Senden" */
#define TXT_OPTIONEN_NETZWERK_CHAT_NACHRICHT 0x1cc3 /* "Nachricht: %t" */
#define TXT_OPTIONEN_LOAD_GAME_FALSCHE_VERSION                                 \
  0x1cc4 /* "$2AFalsche Version eines Savegames!" */
#define TXT_OPTIONEN_LOAD_GAME_SLOT_INFO                                       \
  0x1cc5 /* "$AStadt:$2T%s$5TDatum:$7TA.D.%I, %2i:%2i $A" */
#define TXT_OPTIONEN_LOAD_GAME_SLOT_INFO_LEER                                  \
  0x1cc7 /* "Stadt:$2T$ADatum:$2T$ASpielername:$2T$ABeruf:$2T" */
#define TXT_OPTIONEN_LOAD_GAME_SICHERHEITS_ABFRAGE                             \
  0x1cc9 /* "$2AWollt Ihr den Spielstand wirklich Laden?$N$2T%ia[Ja!]$..." */
#define TXT_OPTIONEN_SAVE_GAME_WARTEN                                          \
  0x1cca /* "$2ABitte warten... Spiel wird gespeichert!" */
#define TXT_OPTIONEN_SAVE_GAME_OVERWRITE                                       \
  0x1ccb /* "$2AWollt Ihr den bereits existierenden Spielstand übersch..." */
#define TXT_OPTIONEN_FILESELECTOR_NEW0 0x1ccc /* "%ia[Okay]" */
#define TXT_OPTIONEN_FILESELECTOR_NEW1 0x1ccd /* "NoName" */
#define TXT_OPTIONEN_MESSAGE_FILTER_BEZEICHNUNG                                \
  0x1cd0                                    /* "Gesetzesänderungen" */
#define TXT_PRIVILEGIEN_BUTTON 0x1cdb       /* "$C%ia[Eure Privilegien]$N" */
#define TXT_PRIVILEGIEN_UEBERSCHRIFT 0x1cdd /* "$C$Z$[Eure Privilegien$]" */
#define TXT_PRV_IM_KERKER                                                      \
  0x1cdf /* "$2A$ZDa Ihr im Kerker zu Gast seid , könnt Ihr keines Eur..." */
#define TXT_BEREITS_GEBRAUCHT                                                  \
  0x1ce0 /* "Ihr habt von diesem Privileg bereits Gebrauch gemacht ..." */
#define TXT_PA_WERBUNG_LISTE 0x1ce1 /* "Um Ehepartner werben" */
#define TXT_PA_WERBUNG_NAME 0x1ce3  /* "$Z$[Um Ehepartner werben$]" */
#define TXT_PA_WERBUNG_DAUER 0x1ce4 /* "Werbedauer: %i Jahre" */
#define TXT_PA_WERBUNG_SICHERHEITSABFRAGE                                      \
  0x1ce5 /* "$Z$[Um Partner werben$]$2A$BWollt Ihr wirklich um $8FF%4N..." */
#define TXT_PA_WERBUNG_EVENT_STATUS                                            \
  0x1ce7 /* "$Z%1N1, Eure Werbung um $8FF%2N3$9FF Gunst wird noch vora..." */
#define TXT_PA_WERBUNG_EVENT_ABLEHNUNG                                         \
  0x1ceb /* "$Z$[Schlechte Nachrichten$]$2A$BEin Brief aus der Familie..." */
#define TXT_PA_WERBUNG_EVENT_ABLEHNUNG_GRUND1                                  \
  0x1cec /* "daß Eure und unsere gesellschaftliche Stellung jetzo zu w..." */
#define TXT_PA_WERBUNG_EVENT_ABLEHNUNG_GRUND2 0x1cee /* "daß ich " */
#define TXT_PA_WERBUNG_EVENT_ABLEHNUNG_WEITER                                  \
  0x1cf0 /* " Dafür habt Ihr gewiß Verständnis, nicht wahr? Ach ja, zu..." */
#define TXT_PA_WERBUNG_EVENT_ABLEHNUNG_SUB 0x1cf1 /* "meine" */
#define TXT_PA_WERBUNG_EVENT_WERBUNG 0x1cf3       /* "$Y$Z$[Eure Werbung$]$N" */
#define TXT_PA_WERBUNG_EVENT_WERBUNG_KOMMENTAR_GESCHENK                        \
  0x1d02 /* "weiß nicht, ob das ernst gemeint ist." */
#define TXT_PA_WERBUNG_EVENT_WERBUNG_GESCHENKE 0x1d11 /* "Einen Schuldschein" */
#define TXT_PA_WERBUNG_EVENT_ZUSAGE                                            \
  0x1d31 /* "$N$Z$[Wunderbare Neuigkeiten$]$N$BGroße Ereignisse werfen..." */
#define TXT_PP_WOHNSITZ_HAUS_LISTE 0x1d33 /* "Erlaubter Wohnsitz: >Haus<" */
#define TXT_PP_WOHNSITZ_HAUS_HILFE                                             \
  0x1d34 /* "Euer Titel >%1s< erlaubt es Euch, eine Hütte oder ein Hau..." */
#define TXT_PA_BERUF_WECHSELN_LISTE 0x1d35 /* "Eure Berufe" */
#define TXT_PA_BERUF_WECHSELN_MENU 0x1d36  /* "$Z$[Eure Berufe$]" */
#define TXT_PA_BERUF_WECHSELN_MENU_MEISTERGRAD                                 \
  0x1d39                            /* "%i. Meistergrad~ %s" */
#define TXT_PA_MEDICUS_LISTE 0x1d3a /* "Medicus aufsuchen." */
#define TXT_PA_MEDICUS_MENU                                                    \
  0x1d3b /* "$Z$[Medicus aufsuchen.$]$N$BWollt Ihr für %a und %T einen..." */
#define TXT_PA_MEDICUS_MENU_JA                                                 \
  0x1d3c /* "$ZNach eingehender >fachmännischer< Untersuchung {r1,5}$N " */
#define TXT_PA_ANKLAGE_ERHEBEN_LISTE 0x1d44 /* "Anklage erheben!" */
#define TXT_PA_ERPRESSUNG_EVENT_VERSUCH_UNMOEGLICH                             \
  0x1d50 /* "$ZLeider besitzt Ihr nicht genug Beweise für eine Erpressung" */
#define TXT_PA_ERPRESSUNG_LISTE 0x1d54     /* "Jemanden erpressen!" */
#define TXT_PA_ERPRESSUNG_INFOZEILE 0x1d55 /* "$ZWen wollt Ihr erpressen?" */
#define TXT_PA_ERPRESSUNG_MENU                                                 \
  0x1d57 /* "$Z$[Erpressung$]$N$BIhr habt die Möglichkeit, $8FF%4N3$9F..." */
#define TXT_PA_ERPRESSUNG_MENU_MISSLUNGEN                                      \
  0x1d59 /* "$ZFehlschlag! Euer Erpressungsversuch hat lediglich dazu ..." */
#define TXT_PA_ERPRESSUNG_MENU_GELUNGEN                                        \
  0x1d5a /* "$ZJaaa! Es ist Euch gelungen, $8FF%4N3$9FF mit Euren Bewe..." */
#define TXT_PA_ERPRESSUNG_EVENT_ERPRESST                                       \
  0x1d5b /* "$Z$[Ihr werdet erpreßt!$]$N$8FF%1N3$9FF erpreßt Euch mit ..." */
#define TXT_PA_ERPRESSUNG_EVENT_TAETER_ERPRESSUNG_BEENDET                      \
  0x1d5c /* "$Z$[Eure Erpressung ist beendet!$]$N$8FF%1N3$9FF läßt sic..." */
#define TXT_PA_ERPRESSUNG_EVENT_OPFER_ERPRESSUNG_BEENDET                       \
  0x1d5d /* "$Z$[Ihr werdet nicht mehr erpreßt!$]$NDie finstere Erpres..." */
#define TXT_PP_WOHNSITZ_BUERGERHAUS_LISTE                                      \
  0x1d5e /* "Erlaubter Wohnsitz: >Bürgerhaus<" */
#define TXT_PP_WOHNSITZ_BUERGERHAUS_HILFE                                      \
  0x1d5f /* "Euer Titel >%1s< erlaubt es Euch, eine Hütte, ein Haus un..." */
#define TXT_PA_FURCHT_EINFLOESSEN_LISTE 0x1d60 /* "Furcht einflößen" */
#define TXT_PA_FURCHT_EINFLOESSEN_INFOZEILE                                    \
  0x1d61 /* "$ZWem wollt Ihr >Furcht einflößen?<" */
#define TXT_PA_FURCHT_EINFLOESSEN_MENU                                         \
  0x1d62 /* "$Z$[Furcht einflößen!$]$N$BWollt Ihr $8FF%3N3$9FF >Angst ..." */
#define TXT_PA_FURCHT_EINFLOESSEN_MENU_JA                                      \
  0x1d63 /* "$ZIhr habt bis zum %D nichts mehr vor $8FF%3N3$9FF zu bef..." */
#define TXT_PA_FURCHT_EINFLOESSEN_EVENT_OPFER                                  \
  0x1d64 /* "$Z$[Jemand flößt Euch Furcht ein!$]$N$8FF%1N3$9FF macht E..." */
#define TXT_PA_BELEIDIGUNG_LISTE 0x1d65     /* "Jemanden beleidigen" */
#define TXT_PA_BELEIDIGUNG_INFOZEILE 0x1d66 /* "$ZWen wollt Ihr beleidigen?" */
#define TXT_PA_BELEIDIGUNG_MENU                                                \
  0x1d67 /* "$Z$[Jemanden beleidigen$]$N$BWollt Ihr $8FF%4N3$9FF für %..." */
#define TXT_PA_BELEIDIGUNG_MENU_SEINENIHREN 0x1d68 /* "seinen" */
#define TXT_PA_BELEIDIGUNG_JA                                                  \
  0x1d6a /* "$Z%s beleidigt Ihr $8FF%4N3$9FF:$N>%s<" */
#define TXT_PA_BELEIDIGUNG_FRAGE_OPFER                                         \
  0x1d6b /* "$B%s werdet Ihr von $8FF%3N3$9FF beleidigt:$N$Z>%s<$N$BWo..." */
#define TXT_PA_BELEIDIGUNG_FRAGE_OPFER_UEBERSCHRIFT                            \
  0x1d6c /* "$Z$[Ihr werdet beleidigt!$]$N" */
#define TXT_PA_BELEIDIGUNG_GELEGENHEIT 0x1d6d /* "Aus Versehen" */
#define TXT_PA_BELEIDIGUNG_TAETER_HAT_DUELL                                    \
  0x1d7f /* "$Z$8FF%1N3$9FF hat leider schon ein Duell ..." */
#define TXT_PA_BELEIDIGUNG_EVENT_TAETER_NEIN                                   \
  0x1d81 /* "$Y$Z$[Schimpf und Schande$]$N$8FF%1N3$9FF erträgt Eure Be..." */
#define TXT_PA_BELEIDIGUNG_OPFER_JA                                            \
  0x1d82 /* "$Y$Z$[Eure Duellforderung$]$NWütend verlangt Ihr von $8FF..." */
#define TXT_PA_BELEIDIGUNG_EVENT_TAETER_JA                                     \
  0x1d83 /* "$Y$Z$[Eine Duellforderung$]$NWütend verlangt $8FF%1N3$9FF..." */
#define TXT_PP_WOHNSITZ_VILLA_LISTE 0x1d84 /* "Erlaubter Wohnsitz: >Villa<" */
#define TXT_PP_WOHNSITZ_VILLA_HILFE                                            \
  0x1d85 /* "Euer Titel >%1s< erlaubt es Euch, eine Hütte, ein Haus, e..." */
#define TXT_PP_LEIBWAECHTER_1_LISTE 0x1d86 /* "Ein Leibwächter" */
#define TXT_PP_LEIBWAECHTER_1_HILFE                                            \
  0x1d87 /* "Euer Titel >%1s< verschafft Euch einen Leibwächter, der E..." */
#define TXT_PP_ERHOEHTE_KREDITWUERDIGKEIT_50_LISTE                             \
  0x1d88 /* "50% erhöhte Kreditwürdigkeit" */
#define TXT_PP_ERHOEHTE_KREDITWUERDIGKEIT_50_HILFE                             \
  0x1d89 /* "Euer Titel >%1s< verschafft Euch bei Euren Gläubigern ein..." */
#define TXT_PP_WOHNSITZ_PALAZZO_LISTE                                          \
  0x1d8a /* "Erlaubter Wohnsitz: >Palazzo<" */
#define TXT_PP_WOHNSITZ_PALAZZO_HILFE                                          \
  0x1d8b /* "Euer Titel >%1s< erlaubt es Euch, eine Hütte, ein Haus, e..." */
#define TXT_PP_LEIBWAECHTER_2_LISTE 0x1d8c /* "Zwei Leibwächter" */
#define TXT_PP_LEIBWAECHTER_2_HILFE                                            \
  0x1d8d /* "Euer Titel >%1s< verschafft Euch zwei Leibwächter, die Eu..." */
#define TXT_PA_SCHEIDUNG_LISTE 0x1d8e /* "Euch scheiden lassen" */
#define TXT_PA_SCHEIDUNG_MENU                                                  \
  0x1d8f /* "$Z$[Scheidung durchsetzen$]$N$BEuer Titel >%1s< gibt Euch..." */
#define TXT_PA_SCHEIDUNG_JA                                                    \
  0x1d90 /* "$ZIhr laßt Euch scheiden und seid wieder frei! Auf zu neu..." */
#define TXT_PP_ERHOEHTE_KREDITWUERDIGKEIT_100_LISTE                            \
  0x1d92 /* "100% erhöhte Kreditwürdigkeit" */
#define TXT_PP_ERHOEHTE_KREDITWUERDIGKEIT_100_HILFE                            \
  0x1d93 /* "Euer Titel >%1s< verschafft Euch bei Euren Gläubigern ein..." */
#define TXT_PP_GERINGERE_WERBUNGSDAUER_50_LISTE                                \
  0x1d94 /* "Halbierte Dauer für Werbung" */
#define TXT_PP_GERINGERE_WERBUNGSDAUER_50_HILFE                                \
  0x1d95 /* "Euer Titel >%1s< hat Euch den Ruf eingebracht, eine auser..." */
#define TXT_PP_AMTSEINKOMMEN_LISTE 0x1d96 /* "Amtseinkommen" */
#define TXT_PP_AMTSEINKOMMEN_HILFE                                             \
  0x1d97 /* "$LAls %s steht Euch eine Aufwandsentschädigung in Höhe vo..." */
#define TXT_PA_ABSETZUNG_BEANTRAGEN_LISTE 0x1d98 /* "Absetzung beantragen" */
#define TXT_PA_ABSETZUNG_BEANTRAGEN_INFOZEILE                                  \
  0x1d99 /* "$ZWessen Absetzung wollt Ihr beantragen?" */
#define TXT_PA_ABSETZUNG_BEANTRAGEN_FEEDBACK_GEHT_NICHT                        \
  0x1d9a /* "$ZJemand anderes hat bereits die Absetzung von $8FF%3N3$9..." */
#define TXT_PA_ABSETZUNG_BEANTRAGEN_FEEDBACK_JA                                \
  0x1d9b /* "$ZIhr beantragt, daß $8FF%1N3$9FF am Ende dieses Jahres a..." */
#define TXT_PP_PACHTANTEIL_LISTE 0x1d9f /* "Anteil an Pachtgebühren" */
#define TXT_PP_PACHTANTEIL_HILFE                                               \
  0x1da0 /* "Als %s stehen Euch 10%% aller bei Pachtversteigerungen ve..." */
#define TXT_PP_IMMUNITAET_LISTE 0x1da1 /* "Immunität" */
#define TXT_PP_IMMUNITAET_HILFE                                                \
  0x1da2 /* "Als %s genießt Ihr Immunität und könnt nicht angeklagt we..." */
#define TXT_PP_BILLIGES_NACHTNEBELTRAINING_LISTE                               \
  0x1da3 /* "Günstiges Training: >Bei Nacht und Nebel<" */
#define TXT_PP_BILLIGES_NACHTNEBELTRAINING_HILFE                               \
  0x1da4 /* "Als %s müßt Ihr beim Training Eures >Bei Nacht und Nebel<..." */
#define TXT_PP_BILLIGES_KAMPFTRAINING_LISTE                                    \
  0x1da5 /* "Günstiges Training: >Kampf<" */
#define TXT_PP_BILLIGES_KAMPFTRAINING_HILFE                                    \
  0x1da6 /* "Als %s müßt Ihr beim Training Eures >Kampf<-Talents nur 7..." */
#define TXT_PP_BILLIGES_RHETORIKTRAINING_LISTE                                 \
  0x1da7 /* "Günstiges Training: >Rhetorik<" */
#define TXT_PP_BILLIGES_RHETORIKTRAINING_HILFE                                 \
  0x1da8 /* "Als %1N5 müßt Ihr beim Training Eures >Rhetorik<-Talents ..." */
#define TXT_PP_BILLIGES_HANDWERKSKUNSTTRAINING_LISTE                           \
  0x1da9 /* "Günstiges Training: >Handwerkskunst<" */
#define TXT_PP_BILLIGES_HANDWERKSKUNSTTRAINING_HILFE                           \
  0x1daa /* "Als %s müßt Ihr beim Training Eures >Handwerkskunst<-Tale..." */
#define TXT_PP_BILLIGE_NIEDERTRACHT_LISTE 0x1dab /* "Billige Niedertracht" */
#define TXT_PP_BILLIGE_NIEDERTRACHT_HILFE                                      \
  0x1dac /* "Als %s seid Ihr bestens mit den ortlichen Meuchelmördern ..." */
#define TXT_PA_UNIQUE_BECIRCEN_LISTE 0x1dad     /* "Becircen" */
#define TXT_PA_UNIQUE_BECIRCEN_INFOZEILE 0x1dae /* "%s wollt Ihr becircen?" */
#define TXT_PA_UNIQUE_BECIRCEN_INFOZEILE_GESCHLECHT 0x1daf /* "Welche Frau" */
#define TXT_PA_UNIQUE_BECIRCEN_OPFER_HAT_FALSCHES_GESCHLECHT                   \
  0x1db1 /* "$ZAber, aber, Ihr könnt nur %s becircen..." */
#define TXT_PA_UNIQUE_BECIRCEN_OPFER_HAT_FALSCHES_GESCHLECHT_MANNFRAU          \
  0x1db2 /* "Frauen" */
#define TXT_PA_UNIQUE_BECIRCEN_MENU                                            \
  0x1db4 /* "$Z$[Jemanden becircen$]$N$BIhr könnt zwischen 1 und 5 AP'..." */
#define TXT_PA_UNIQUE_BECIRCEN_MENU_JA                                         \
  0x1db5 /* "$ZIhr macht $8FF%3N3$9FF schöne Augen und noch bessere Ko..." */
#define TXT_PA_UNIQUE_GEGENSPIONAGE_LISTE 0x1db6 /* "Gegenspionage" */
#define TXT_PA_UNIQUE_GEGENSPIONAGE_MENU                                       \
  0x1db7 /* "$Z$[Gegenspionage$]$N$BWollt Ihr Euren berüchtigten Einfl..." */
#define TXT_PA_UNIQUE_GEGENSPIONAGE_MENU_JA_ERFOLG                             \
  0x1db8 /* "$ZEs ist Euch gelungen, folgende Spione gegen ihren Auftr..." */
#define TXT_PA_UNIQUE_GEGENSPIONAGE_MENU_JA_KEIN_ERFOLG                        \
  0x1dba /* "$ZDie gute Nachricht ist: Niemand spioniert zur Zeit gege..." */
#define TXT_PP_UNIQUE_FOLTER_VORTAEUSCHEN_LISTE                                \
  0x1dbb /* "Folter vortäuschen" */
#define TXT_PP_UNIQUE_FOLTER_VORTAEUSCHEN_HILFE                                \
  0x1dbc /* "Als %s könnt Ihr - eine entsprechende >Zuwendung< des Del..." */
#define TXT_PP_UNIQUE_VORZEITIGE_ENTLASSUNG_LISTE                              \
  0x1dbd /* "Gefangene Vorzeitig entlassen" */
#define TXT_PP_UNIQUE_VORZEITIGE_ENTLASSUNG_HILFE                              \
  0x1dbe /* "Als %s könnt Ihr Gefangene, die darum bitten, vorzeitig a..." */
#define TXT_PP_UNIQUE_2_BILLIGES_BAUEN_LISTE                                   \
  0x1dbf /* "Verbilligter Gebäudebau" */
#define TXT_PP_UNIQUE_2_BILLIGES_BAUEN_HILFE                                   \
  0x1dc0 /* "Als %1N5 müßt Ihr 15%% weniger für den Neubau von Gebäude..." */
#define TXT_PA_UNIQUE_UNTERSCHLAGUNG_LISTE 0x1dc1 /* "Geld unterschlagen" */
#define TXT_PA_UNIQUE_UNTERSCHLAGUNG_MENU                                      \
  0x1dc2 /* "$Z$[Geld unterschlagen$]$N$BAls %1N5 könnt Ihr einmal pro..." */
#define TXT_PA_UNIQUE_UNTERSCHLAGUNG_FEEDBACK                                  \
  0x1dc3 /* "$ZEs gelingt Euch, unbemerkt %T in Eurer Tasche verschwin..." */
#define TXT_PP_UNIQUE_STAEDTISCHER_BAU_1_LISTE 0x1dc4 /* "Städtischer Bau" */
#define TXT_PP_UNIQUE_STAEDTISCHER_BAU_1_HILFE                                 \
  0x1dc5 /* "$N$BAls %1N5 habt Ihr das Privileg und die Pflicht, für d..." */
#define TXT_PP_UNIQUE_STAEDTISCHER_BAU_2_LISTE 0x1dc6 /* "Städtischer Bau" */
#define TXT_PP_UNIQUE_STAEDTISCHER_BAU_2_HILFE                                 \
  0x1dc7 /* "$N$BAls %1N5 habt Ihr das Privileg und die Pflicht, für d..." */
#define TXT_PA_UNIQUE_SESSEL_VERTAUSCHEN_LISTE                                 \
  0x1dc8 /* "Amtssessel vertauschen" */
#define TXT_PA_UNIQUE_SESSEL_VERTAUSCHEN_MENUE                                 \
  0x1dc9 /* "$Z$[Sessel vertauschen$]$N$BWollt Ihr für %a die Amtssess..." */
#define TXT_PA_UNIQUE_SESSEL_VERTAUSCHEN_MENUE_JA                              \
  0x1dca /* "$Z>Ziemlich< unbemerkt vertauscht Ihr die Stühle ..." */
#define TXT_PA_UNIQUE_SESSEL_VERTAUSCHEN_MENUE_NICHT_MOEGLICH                  \
  0x1dcb /* "Da eines der beiden Ämter nicht besetzt ist könnt ihr die..." */
#define TXT_PA_UNIQUE_SESSEL_VERTAUSCHEN_MENUE_EVENT_OPFER                     \
  0x1dcc /* "$Z$[Ihr habt ein anderes Amt!$]$N$8FF%1N3$9FF hat sich en..." */
#define TXT_PA_UNIQUE_SESSEL_VERTAUSCHEN_MENUE_EVENT_ANDERE                    \
  0x1dcd /* "$Z$[Ein Amtswechsel findet statt!$]$N$8FF%1N3$9FF hat sic..." */
#define TXT_PA_UNIQUE_HASS_ERZEUGEN_LISTE                                      \
  0x1dce /* "Zwischen 2 Personen Haß erzeugen" */
#define TXT_PA_UNIQUE_HASS_ERZEUGEN_INFOZEILE_1                                \
  0x1dcf /* "$ZWer soll Haß empfinden?" */
#define TXT_PA_UNIQUE_HASS_ERZEUGEN_INFOZEILE_2                                \
  0x1dd0 /* "$ZMit wem soll $8FF%1N3$9FF verfeindet werden?" */
#define TXT_PA_UNIQUE_HASS_ERZEUGEN_MENUE                                      \
  0x1dd1 /* "$Z$[Haß erzeugen]$N$BWollt Ihr für %a und %T zwischen $8F..." */
#define TXT_PA_UNIQUE_HASS_ERZEUGEN_MENUE_JA                                   \
  0x1dd2 /* "$ZIhr verbreitet übelste Nachrichten unter $8FF%3N3$9FF u..." */
#define TXT_PA_UNIQUE_HASS_ERZEUGEN_MENUE_EVENT_OPFER                          \
  0x1dd3 /* "$Y$Z$[Jemand haßt Euch!$]$N$8FF%1N3$9FF beschuldigt Euch,..." */
#define TXT_PP_UNIQUE_SPITZELMEISTER_LISTE                                     \
  0x1dd4 /* "Meister der Bespitzelung" */
#define TXT_PP_UNIQUE_SPITZELMEISTER_HILFE                                     \
  0x1dd5 /* "Als %s seid Ihr ein Meister im Bespitzeln Eurer Gegner: J..." */
#define TXT_PA_UNIQUE_VERHOER_LISTE 0x1dd6 /* "Verhör vornehmen" */
#define TXT_PA_UNIQUE_VERHOER_INFOZEILE                                        \
  0x1dd7 /* "$ZWen wollt Ihr einem >Verhör unterziehen<?" */
#define TXT_PA_UNIQUE_VERHOER_MENUE                                            \
  0x1dd8 /* "$Z$[Verhör vornehmen]$N$BWollt Ihr für %a $8FF%4N3$9FF ei..." */
#define TXT_PA_UNIQUE_VERHOER_MENUE_JA                                         \
  0x1dd9 /* "$ZIhr zerrt $8FF%4N3$9FF zu einem Verhör. Nach >einiger Z..." */
#define TXT_PA_UNIQUE_VERHOER_MENUE_EVENT_OPFER                                \
  0x1dda /* "$A$Z$[Ihr werdet verhört!$]$N$8FF%1N3$9FF schleppt Euch z..." */
#define TXT_PA_UNIQUE_ARBEITER_AUSWEISEN_LISTE 0x1ddb /* "Arbeiter ausweisen" */
#define TXT_PA_UNIQUE_ARBEITER_AUSWEISEN_INFOZEILE                             \
  0x1ddc /* "$ZAus welchem Betrieb soll jemand ausgewiesen werden?" */
#define TXT_PA_UNIQUE_ARBEITER_AUSWEISEN_MENUE                                 \
  0x1ddd /* "$Z$[Arbeiter ausweisen]$N$BWollt Ihr für %a aus $8FF%2N3$..." */
#define TXT_PA_UNIQUE_ARBEITER_AUSWEISEN_MENUE_JA                              \
  0x1dde /* "$ZIhr laßt einen Arbeiter festnehmen und verbannt die arm..." */
#define TXT_PA_UNIQUE_ARBEITER_AUSWEISEN_MENUE_EVENT_OPFER                     \
  0x1ddf /* "$Z$[Ein Arbeiter wurde verbannt!$]$N$8FF%1N3$9FF läßt unt..." */
#define TXT_PA_UNIQUE_BEKEHREN_LISTE 0x1de0 /* "Bevölkerung bekehren" */
#define TXT_PA_UNIQUE_BEKEHREN_MENUE                                           \
  0x1de1 /* "$Z$[Bevölkerung bekehren]$N$BWollt Ihr für %a und %T vers..." */
#define TXT_PA_UNIQUE_BEKEHREN_MENUE_JA                                        \
  0x1de2 /* "$ZIhr schickt Eure >Verkünder des wahren Glaubens< durch ..." */
#define TXT_PA_UNIQUE_FRIEDEN_STIFTEN_LISTE                                    \
  0x1de3 /* "Zwischen 2 Personen Frieden stiften" */
#define TXT_PA_UNIQUE_FRIEDEN_STIFTEN_INFOZEILE_1                              \
  0x1de4 /* "$ZWer soll jemanden mögen?" */
#define TXT_PA_UNIQUE_FRIEDEN_STIFTEN_INFOZEILE_2                              \
  0x1de5 /* "$ZWen soll $8FF%1N3$9FF mögen?" */
#define TXT_PA_UNIQUE_FRIEDEN_STIFTEN_MENUE                                    \
  0x1de6 /* "$Z$[Haß erzeugen$]$N$BWollt Ihr für %a zwischen $8FF%3N3$..." */
#define TXT_PA_UNIQUE_FRIEDEN_STIFTEN_MENUE_JA                                 \
  0x1de7 /* "$ZIhr haltet $8FF%3N3$9FF und $8FF%3N3$9FF einen langen V..." */
#define TXT_PA_UNIQUE_FRIEDEN_STIFTEN_MENUE_EVENT_OPFER                        \
  0x1de8 /* "$N$Z$[Jemand mag Euch!$]$N$8FF%1N3$9FF reicht Euch freund..." */
#define TXT_PA_UNIQUE_ABBITTE_LEISTEN_LISTE 0x1de9 /* "Abbitte leisten" */
#define TXT_PA_UNIQUE_ABBITTE_LEISTEN_MENUE                                    \
  0x1dea /* "$Z$[Abbitte leisten]$N$BIhr könnt zwischen 1 und 9 AP's d..." */
#define TXT_PA_UNIQUE_ABBITTE_LEISTEN_MENUE_JA                                 \
  0x1deb /* "$ZIhr betet und ein Leuchten strahlt plötzlich durch eine..." */
#define TXT_PA_UNIQUE_INQUISITOR_BESTELLEN_LISTE                               \
  0x1dec /* "Inquisitionsprozeß anstrengen" */
#define TXT_PA_UNIQUE_WUNDER_WIRKEN_LISTE 0x1df5 /* "Wunder wirken" */
#define TXT_PA_UNIQUE_WUNDER_WIRKEN_MENUE                                      \
  0x1df6 /* "$Z$[Wunder wirken$]$N$BDa Ihr - ob Eures Amtes - dem Herr..." */
#define TXT_PA_UNIQUE_WUNDER_WIRKEN_WUNDER_UEBERSCHRIFT                        \
  0x1df7 /* "$Z$[Ein Wunder geschieht!$]$N$B$8FF%1N3$9FF wirkt ein Wun..." */
#define TXT_PA_UNIQUE_WUNDER_WIRKEN_WUNDER_MADONNA                             \
  0x1df8 /* "Die hölzerne Madonna in $8FF%2N3$9FF %3G vergießt blutrot..." */
#define TXT_PA_UNIQUE_WUNDER_WIRKEN_WUNDER_GESUNDHEIT                          \
  0x1df9 /* "Durch göttliche Fügung verbessert sich die Gesundheit vie..." */
#define TXT_PA_UNIQUE_WUNDER_WIRKEN_WUNDER_BLITZSCHLAG                         \
  0x1dfc /* "Ein furchtbares Gewitter zieht auf und $8FF%2N3$9FF %1G w..." */
#define TXT_PA_UNIQUE_WUNDER_WIRKEN_WUNDER_UMNACHTUNG                          \
  0x1dfd /* "$8FF%1N3$9FF fällt urplötzlich in geistige Umnachtung und..." */
#define TXT_PA_UNIQUE_WUNDER_WIRKEN_WUNDER_TALENTPLUS                          \
  0x1dfe /* "Der Segen der Erkenntnis scheint auf $8FF%4N3$9FF. Nach e..." */
#define TXT_PA_UNIQUE_WUNDER_WIRKEN_WUNDER_GOLDREGEN                           \
  0x1dff /* "Über $8FF%2N3$9FF %1G regnet es plötzlich Münzen. Es geli..." */
#define TXT_PP_BILLIGE_RESTAURATION_HERZOG_LISTE                               \
  0x1e01 /* "Schnellere Restauration" */
#define TXT_PP_BILLIGE_RESTAURATION_HERZOG_HILFE                               \
  0x1e02 /* "Durch Euren Titel >%s< wird die Dauer für Renovierungen u..." */
#define TXT_PP_BILLIGE_RESTAURATION_FUERST_LISTE                               \
  0x1e03 /* "Schnellere Restauration" */
#define TXT_PP_BILLIGE_RESTAURATION_FUERST_HILFE                               \
  0x1e04 /* "Durch Euren Titel >%s< wird die Dauer für Renovierungen u..." */
#define TXT_PP_BILLIGE_RESTAURATION_REICHSFUERST_LISTE                         \
  0x1e05 /* "Schnellere Restauration" */
#define TXT_PP_BILLIGE_RESTAURATION_REICHSFUERST_HILFE                         \
  0x1e06 /* "Durch Euren Titel >%s< wird die Dauer für Renovierungen u..." */
#define TXT_PA_EINFLUSS_ERZEUGEN_LISTE 0x1e07 /* "Einschmeicheln" */
#define TXT_PA_EINFLUSS_ERZEUGEN_INFOZEILE_1                                   \
  0x1e08 /* "$ZBei wem wollt Ihr Euch einschmeicheln?" */
#define TXT_PA_EINFLUSS_ERZEUGEN_MENUE                                         \
  0x1e09 /* "$Z$[Einschmeicheln$]$N$BWollt Ihr Euer Ansehen bei $8FF%3..." */
#define TXT_PA_EINFLUSS_ERZEUGEN_EVENT_OPFER_1                                 \
  0x1e0a /* "$Z$[Eine angeregte Unterhaltung$]$N$B$8FF%1N3$9FF beginnt..." */
#define TXT_PA_EINFLUSS_ERZEUGEN_EVENT_OPFER_2                                 \
  0x1e0b /* "$Z$[Ein unmöglicher Auftritt!$]$N$BWährend sich $8FF%1N3$..." */
#define TXT_PA_AMTSRAUSWURF_LISTE 0x1e0d /* "Oberste Amtsverwaltung" */
#define TXT_PA_AMTSRAUSWURF_INFOZEILE                                          \
  0x1e0e /* "$ZWelche Amtsperson wollt Ihr entlassen?" */
#define TXT_PA_AMTSRAUSWURF_MENUE                                              \
  0x1e0f /* "$Z$[Oberste Amtsverwaltung$]$N$BWollt Ihr $8FF%4N3$9FF fü..." */
#define TXT_PA_AMTSRAUSWURF_EVENT_OPFER                                        \
  0x1e10 /* "$Z$[Ihr werdet aus Eurem Amt entlassen$]$N$B$8FF%1N3$9FF ..." */
#define TXT_PP_VERBILLIGTE_BESTECHUNG_LISTE                                    \
  0x1e11 /* "Erfolgreichere Bestechung" */
#define TXT_PP_VERBILLIGTE_BESTECHUNG_HILFE                                    \
  0x1e12 /* "Solange Ihr >%s< seid, werdet Ihr mit Bestechungsgeldern ..." */
#define TXT_PP_MEISTERSCHLEICHER_LISTE 0x1e13 /* "Meister der Täuschung" */
#define TXT_PP_MEISTERSCHLEICHER_HILFE                                         \
  0x1e14 /* "Solange Ihr das Amt %b >%2s< innehabt, erhaltet Ihr drei ..." */
#define TXT_PA_STADTRAT_EINFLUSS_LISTE 0x1e15 /* "Stadtrat anweisen" */
#define TXT_PA_STADTRAT_EINFLUSS_INFOZEILE                                     \
  0x1e16 /* "$ZWelche Amtsperson wollt Ihr anweisen?" */
#define TXT_PA_STADTRAT_EINFLUSS_MENUE                                         \
  0x1e17 /* "$Z$[Stadtrat anweisen$]$N$BWollt Ihr für 1 Jahr die Amtpr..." */
#define TXT_PA_STADTRAT_EINFLUSS_EVENT_OPFER                                   \
  0x1e18 /* "$Z$[Ihr erhaltet eine Anweisung$]$N$B$8FF%1N3$9FF übernim..." */
#define TXT_PP_HEERFUEHRER_LISTE 0x1e1a /* "Oberster Feldherr" */
#define TXT_PP_HEERFUEHRER_HILFE                                               \
  0x1e1b /* "Als >%s< erhaltet Ihr bis zu 3 Sterne zusätzlich in Eurem..." */
#define TXT_PA_KIRCHE_EINFLUSS_LISTE 0x1e1c /* "Kirchliche Ebene anweisen" */
#define TXT_PA_KIRCHE_EINFLUSS_INFOZEILE                                       \
  0x1e1d /* "$ZWelche Amtsperson wollt Ihr anweisen?" */
#define TXT_PA_KIRCHE_EINFLUSS_MENUE                                           \
  0x1e1e /* "$Z$[Stadtrat anweisen]$N$BWollt Ihr für 1 Jahr die Amtpri..." */
#define TXT_PA_KIRCHE_EINFLUSS_EVENT_OPFER                                     \
  0x1e1f /* "$Z$[Ihr erhaltet eine Anweisung]$N$B$8FF%1N3$9FF übernimm..." */
#define TXT_PP_MEISTERREDNER_LISTE 0x1e21 /* "Meister der Redekunst" */
#define TXT_PP_MEISTERREDNER_HILFE                                             \
  0x1e22 /* "Als >%s< erhaltet Ihr bis zu 3 Sterne zusätzlich in Eurem..." */
#define TXT_PA_AMT_NIEDERLEGEN_LISTE 0x1e23 /* "Amt niederlegen" */
#define TXT_PA_AMT_NIEDERLEGEN_MENUE                                           \
  0x1e24 /* "$Z$[Amt niederlegen$]$N$BWollt Ihr Euer Amt als >%s< nied..." */
#define TXT_GEDICHT_EVENT_UNMOEGLICH_KEIN_BARDE                                \
  0x1e26 /* "$Z$[Lesungen und Vorträge$]$2AZu mancher Zeit sieht er di..." */
#define TXT_GEDICHT_EVENT_UNMOEGLICH_SCHON_GEHOERT                             \
  0x1e27 /* "$Z$[Ihr lauschtet bereits$]$2AIhr habt der Darbietung in ..." */
#define TXT_GEDICHT_EVENT_UNMOEGLICH_KEIN_GELD                                 \
  0x1e28 /* "$Z$[Ihr könnt nicht zahlen$]$2ALeider habt Ihr nicht genü..." */
#define TXT_GEDICHT_MSG                                                        \
  0x1e29 /* "$Y$Z$[Gedichtslesung$]$2ADie Nachricht hat sich wie ein L..." */
#define TXT_GEDICHT_EVENT                                                      \
  0x1e2a /* "$Z$[Gedichtslesung$]$2A%s$NWollt Ihr %T an Eintrittsgeld ..." */
#define TXT_GEDICHT_TYPEN_BARDE                                                \
  0x1e2b /* "Ein bauchfreie Hemden tragender Barde" */
#define TXT_GEDICHT_TYPEN_BARDEN                                               \
  0x1e35 /* "Eine Gruppe von baumlangen Barden" */
#define TXT_GEDICHT_ENDE_HEAD                                                  \
  0x1e5c /* "$Z$[Herzlichen Glückwunsch!$]$N$BIhr habt die Lesung auf ..." */
#define TXT_GEDICHT_ENDE_GUNSTPLUS                                             \
  0x1e5d /* "Ob Eurer beeindruckenden neuen Kenntnisse steigt Eure Gun..." */
#define TXT_GEDICHT_ENDE_TALENTPLUS                                            \
  0x1e5e /* "Der Vortrag hat Eurer Wissen im Talent >%s< etwas gesteig..." */
#define TXT_GEDICHT_ENDE_FASELGEDICHT                                          \
  0x1e5f /* "Nach dem Vortrage fühlt Ihr Euch zufrieden..." */
#define TXT_PANEL_AP 0x1ef9        /* "$Y$Z$[Eure Aktionspunkte$]$N" */
#define TXT_PANEL_AP_RUNDEN 0x1eff /* "$LRunden APs:$R+%a$A" */
#define TXT_PANEL_GELD 0x1f00      /* "Ihr habt kein Geld" */
#define TXT_STADTINFOS_REICHTUM_INFOS_UEBERSCHRIFT                             \
  0x1f0e /* "$Z$[Informationen >%s< im %D$]$2A" */
#define TXT_STADTINFOS_REICHTUM_INFOS_EINWOHNER                                \
  0x1f14 /* "$ZDie Einwohnerzahl der Stadt beträgt %i Köpfe.$N" */
#define TXT_STADTINFOS_REICHTUM_INFOS_ZUFRIEDENHEIT                            \
  0x1f15 /* "$ZDie Bevölkerung ist mit ihrer Situation %s...$A" */
#define TXT_STADTINFOS_REICHTUM_INFOS_ZUFRIEDENHEIT_SUB                        \
  0x1f16 /* "äußerst unzufrieden" */
#define TXT_STADTINFOS_REICHTUM_INFOS_VERBRECHEN                               \
  0x1f1b /* "$ZDie Häufigkeit von Verbrechen ist %s...$A" */
#define TXT_STADTINFOS_REICHTUM_INFOS_VERBRECHEN_SUB                           \
  0x1f1c /* "verschwindend gering" */
#define TXT_STADTINFOS_REICHTUM_INFOS_ARBEITSLOSENQUOTE                        \
  0x1f21 /* "$ZDie Arbeitslosenquote beträgt %i %%. $A" */
#define TXT_STADTINFOS_REICHTUM_INFOS_OBDACHLOSE                               \
  0x1f22 /* "$Z%i %% der Einwohner nächtigen auf den Straßen.$A" */
#define TXT_STADTINFOS_REICHTUM_INFOS_CONTROLS 0x1f25 /* "Einwohner" */
#define TXT_STATISTIK_DYNASTIEN 0x1f35   /* "$Z$[Vergleich der Dynastien$]" */
#define TXT_GELDSACK_INVENTAR 0x1f3b     /* "Gegenstände benutzen" */
#define TXT_GELDINFO_UEBERSCHRIFT 0x1f3e /* "$Z$[Eure Münzen und Kredite$]" */
#define TXT_GELDINFO_KREDITE                                                   \
  0x1f41 /* "$A$Z%1G$A$ZKredit über %T$A$Zzu %i%% Zinsen$A$ZRückzahlba..." */
#define TXT_PANEL_ROLLOVER_INVENTAR 0x1f42    /* "Inventar öffnen" */
#define TXT_PANEL_ROLLOVER_FINANZEN 0x1f43    /* "Geld und Besitz" */
#define TXT_PANEL_ROLLOVER_PRIVILEGIEN 0x1f44 /* "Eure Privilegien" */
#define TXT_PANEL_ROLLOVER_STAMMBAUM 0x1f45   /* "Stammbaum" */
#define TXT_PANEL_ROLLOVER_KARTE 0x1f46       /* "Karte" */
#define TXT_PANEL_ROLLOVER_STADTWAPPEN 0x1f47 /* "Stadtinformationen" */
#define TXT_PANEL_ROLLOVER_PUNKTE 0x1f48      /* "Dynastienvergleich" */
#define TXT_SPIELERINFO_OPTIONSZEILE_MISSIONSZIEL                              \
  0x1f49                                              /* "%ia[Missionsziel]" */
#define TXT_SPIELERINFO_OPTIONSZEILE_GESCHENCK 0x1f4b /* "Geldgeschenk" */
#define TXT_SPIELERINFO_OPTIONSZEILE_GESCHENCK_MENU                            \
  0x1f4c /* "$Z$[Ein Geschenk machen$]$N" */
#define TXT_SPIELERINFO_OPTIONSZEILE_SPIELER_WECHSELN                          \
  0x1f50 /* "$L%ia[Mit %1N3 weiterspielen]" */
#define TXT_SPIELERINFO_OPTIONSZEILE_MENU                                      \
  0x1f51 /* "$Z$[Den Charakter wechseln$]$2A$BWollt Ihr wirklich mit %..." */
#define TXT_SPIELERINFO_OPTIONSZEILE_UEBERSCHRIFT 0x1f53 /* "$Z$[%1N2$]" */
#define TXT_SPIELERINFO_OPTIONSZEILE_LINKS_OBEN_1 0x1f54 /* "Alter: " */
#define TXT_SPIELERINFO_OPTIONSZEILE_LINKS_OBEN_2 0x1f5b /* "%s %s" */
#define TXT_SPIELERINFO_OPTIONSZEILE_RECHTS_OBEN 0x1f61  /* "Talente" */
#define TXT_STATISTIK_RUNDEN_ENDE_STEUERN 0x1f64         /* "Keine Steuer" */
#define TXT_INFOPANEL_BAUEN 0x1f6a                       /* "Bauen" */
#define TXT_INFOPANEL_OPTIONEN 0x1f6b                    /* "Optionen" */
#define TXT_HILFE_CONTACT_EINKAUF 0x1f70                 /* "Einkaufen" */
#define TXT_HILFE_CONTACT_GELAGE                                               \
  0x1f72 /* "Gelage veranstalten"; the hover text of the contact_GELAGE plate (ai_GelageWindow) */
#define TXT_HILFE_CONTACT_LAGER 0x1f74 /* "Warenlager" */
#define TXT_HILFE_CONTACT_PRODUKTION                                           \
  0x1f76 /* "Waren herstellen"; the hover text of the production plates (contact_PRODUKTION / _METALL; ai_ProductionGoodsWindow) */
#define TXT_HILFE_CONTACT_TRANSPORT 0x1f78 /* "Karren verschicken" */
#define TXT_HILFE_CONTACT_ANGRIFF                                              \
  0x1f7a /* "Gebäude angreifen"; the hover text of the contact_ANGRIFF plate (its click opens ai_OpenPickpocket) */
#define TXT_HILFE_CONTACT_AUF_LAUER_LEGEN                                      \
  0x1f7c /* "Transporten auflauern"; the hover text of the contact_AUF_LAUER_LEGEN plate (its click opens ai_BreakInWindow) */
#define TXT_HILFE_CONTACT_AUSRUESTEN                                           \
  0x1f7e /* "Mit Waffen ausrüsten"; the hover text of the AUSRUESTEN plate and of the weapon stand ub_STAENDER_WAFFEN (both open ai_EquipWindow); the wording is unknown */
#define TXT_HILFE_CONTACT_GEBAEUDE_AUSSPIONIEREN                               \
  0x1f88 /* "Gebäude auskundschaften"; the hover text of the contact_GEBAEUDE_AUSSPIONIEREN plate (its click opens ai_OpenSpying) */
#define TXT_HILFE_CONTACT_RAZZIA                                               \
  0x1f90 /* "Razzia"; the hover text of the contact_RAZZIA plate of the room 0x14c listener (ai_GuildHallListener); the wording is unknown */
#define TXT_HILFE_CONTACT_REGENERATION                                         \
  0x1f92 /* "Regeneration"; the hover text of the contact_REGENERATION plate (its click opens ai_TrainingWindow) */
#define TXT_HILFE_CONTACT_SCHUTZGELD_ERPRESSEN                                 \
  0x1f94 /* "Schutzgeld erpressen"; the hover text of the contact_SCHUTZGELD_ERPRESSEN plate (its click opens ai_OpenBribe) */
#define TXT_HILFE_CONTACT_TASCHENDIEBSTAHL                                     \
  0x1f96 /* "Taschendiebstahl"; the hover text of the contact_TASCHENDIEBSTAHL plate (ai_ThievesGuildListener -> ai_PickpocketGangWindow) */
#define TXT_HILFE_FERNEINKAUF                                                  \
  0x1f9a /* "Einkaufen"; the hover text of the FERNEINKAUF plate (ai_FarTradeContact) */
#define TXT_HILFE_VERKAUF                                                      \
  0x1fa2 /* "Waren feilbieten"; the hover text of the VERKAUF plate (ai_FarTradeContact) */
#define TXT_HILFE_CONTACT_VERMOEGENSUEBERSICHT                                 \
  0x1fa4 /* "Kreditwürdigkeit einsehen" */
#define TXT_HILFE_CONTACT_EINKAUF_SKRIPTE 0x1faa /* "Schriftstücke kaufen" */
#define TXT_HILFE_CONTACT_PRODUKTION_SCHREIBEN                                 \
  0x1fae /* "Schreiben & Drucken" */
#define TXT_HILFE_CONTACT_PRODUKTION_MISCHEN                                   \
  0x1fb4 /* "Anmischen"; the hover text of the contact_PRODUKTION_MISCHEN plate (ai_MixingContact) */
#define TXT_HILFE_CONTACT_PRODUKTION_PARFUMERIE 0x1fb6 /* "Düfte mischen" */
#define TXT_HILFE_CONTACT_ABBAUEN                                              \
  0x1fba /* "Abbauen"; the hover text of the extraction plate (contact_ABBAUEN / contact_ABBAU, ai_MiningContact); the wording is unknown */
#define TXT_HILFE_CONTACT_EINKAUF_METALL 0x1fbc /* "Einkaufen" */
#define TXT_HILFE_CONTACT_EINKAUF_STEIN 0x1fbe  /* "Einkaufen" */
#define TXT_HILFE_CONTACT_SUCHEN_ERZ                                           \
  0x1fc4 /* "Nach neuen Adern suchen"; the hover text of the ore-search plate (contact_SUCHEN_ERZ, ai_MiningContact); the wording is unknown */
#define TXT_HILFE_CONTACT_SUCHEN_STEIN                                         \
  0x1fc6 /* "Nach neuen Vorkommen suchen"; the hover text of the stone-search plate (contact_SUCHEN_STEIN, ai_StoneKontorContact) */
#define TXT_HILFE_CONTACT_BEWERBEN 0x1fc8     /* "Auf ein Amt bewerben" */
#define TXT_HILFE_CONTACT_BUERGERRECHT 0x1fca /* "Bürgerrecht erwerben" */
#define TXT_HILFE_CONTACT_GEB_KAUFEN 0x1fcc /* "Zum Verkauf stehende Gebäude" */
#define TXT_HILFE_CONTACT_TAGESORDNUNG 0x1fd0 /* "Tagesordnung" */
#define TXT_HILFE_CONTACT_PRODUKTION_SCHMIEDEN                                 \
  0x1fd2 /* "Schmieden"; the hover text of the contact_PRODUKTION_SCHMIEDEN plate (ai_SmithyContact) */
#define TXT_HILFE_CONTACT_PRODUKTION_STEINMETZ                                 \
  0x1fd4 /* "Steinmetzwaren produzieren"; the hover text of the contact_PRODUKTION_STEINMETZ plate (ai_StonecutterContact) */
#define TXT_HILFE_CONTACT_PRODUKTION_TISCHLER                                  \
  0x1fd6 /* "Hämmern & Sägen"; the hover text of the contact_PRODUKTION_TISCHLER plate (ai_CarpenterContact) */
#define TXT_HILFE_CONTACT_EINKAUF_HOLZ 0x1fd8 /* "Einkaufen" */
#define TXT_HILFE_CONTACT_PRODUKTION_HOLZ                                      \
  0x1fda /* "Hölzer zusägen"; the hover text of the contact_PRODUKTION_HOLZ plate */
#define TXT_HILFE_CONTACT_PRODUKTION_BRAUEN                                    \
  0x1fdc /* "Brauen & Brennen"; the hover text of the contact_PRODUKTION_BRAUEN plate (ai_BreweryContact) */
#define TXT_HILFE_CONTACT_BEI_NACHT_UND_NEBEL                                  \
  0x1fe8 /* ">Bei Nacht & Nebel< verbessern" */
#define TXT_HILFE_CONTACT_HANDWERKSKUNST                                       \
  0x1ff0 /* ">Handwerkskunst< verbessern" */
#define TXT_HILFE_CONTACT_MEISTERPRUEFUNG                                      \
  0x1ff4 /* "Neuen Meistergrad erlangen" */
#define TXT_HILFE_CONTACT_VERHANDELN                                           \
  0x1ffe /* ">Verhandlungsgeschick< verbessern" */
#define TXT_CREDITS                                                            \
  0x2004 /* "$C$Z4HEAD Studios$N$9<$RLead-Designer$0<$9>$LLars Martens..." */
#define TXT_AR_UEBERSCHRIFT 0x2005     /* "$Z$[Abrechnung$]" */
#define TXT_AR_2_UEBERSCHRIFT 0x2007   /* "$Z$[Jahresübersicht$]$2A" */
#define TXT_AR_2_PUNKTE_VERKAUF 0x2008 /* "$LWarenverkäufe:$R+%T$A" */
#define TXT_AR_2_PUNKTE_EINKAUF 0x2009 /* "$LWareneinkäufe:$R-%T$A" */
#define TXT_AR_2_PUNKTE_PLUENDERUNG                                            \
  0x200b /* "$LWaren aus eroberten Gebäuden:$R+%T$A" */
#define TXT_AR_2_PUNKTE_TASCHENDIEBSTAHL                                       \
  0x200c                                 /* "$LTaschendiebstahl:$R+%T$A" */
#define TXT_AR_2_PUNKTE_EINBRUCH 0x200d  /* "$LEinbrüche:$R+%T$A" */
#define TXT_AR_2_PUNKTE_LOESEGELD 0x2010 /* "$LLösegelder:$R+%T$A" */
#define TXT_AR_2_PUNKTE_GEB_ERWEITERUNG                                        \
  0x2014                               /* "$LGebäude-Erweiterungen:$R-%T$A" */
#define TXT_AR_2_PUNKTE_GEB_BAU 0x2015 /* "$LGebäude-Neubauten:$R-%T$A" */
#define TXT_AR_2_PUNKTE_REPERATUR                                              \
  0x2016 /* "$LReparaturen + Sanierungen:$R-%T$A" */
#define TXT_AR_2_PUNKTE_HANDGELD 0x201a /* "$LHandgelder:$R-%T$A" */
#define TXT_AR_2_PUNKTE_TILGUNG 0x201b  /* "$LKredittilgung:$R-%T$A" */
#define TXT_AR_2_PUNKTE_FINSTERE_MASSNAHMEN                                    \
  0x201c                                /* "$LFinstere Massnahmen:$R-%T$A" */
#define TXT_AR_2_PUNKTE_SONSTIGE 0x201d /* "$LSonstige Ausgaben:$R-%T$A" */
#define TXT_AR_2_PUNKTE_KEINE_UMSAETZE                                         \
  0x201e                               /* "$ZDieses Jahr keine Umsätze.$A" */
#define TXT_AR_4 0x2029                /* "$A$LBarvermögen:$R%T$2A" */
#define TXT_ARM_ZINS_EINNAHMEN 0x2048  /* "$LZinseinnahmen:$R+%T$A" */
#define TXT_ARM_EINKOMMEN 0x2049       /* "$LEinkommen als %s:$R+%T$A" */
#define TXT_ARM_PERSONAL_GESAMT 0x204a /* "$LPersonalkosten gesamt:$R-%T$A" */
#define TXT_ARM_ZINS_AUSGABEN 0x204b   /* "$LZinsausgaben:$R-%T$A" */
#define TXT_ARM_GESAMT_3 0x204c        /* "$N$LGesamt:$R%T$A" */
#define TXT_ARM_RUNDEN_GEWINN                                                  \
  0x204d /* "$2A$LIn dieser Runde beträgt Euer Gewinn:$R+%T$A" */
#define TXT_ARM_RUNDEN_VERLUST                                                 \
  0x204e /* "$2A$LIn dieser Runde beträgt Euer Verlust:$R%T$A" */
#define TXT_RB_ARBEITSZEIT                                                     \
  0x2051 /* "$C$A$Z$[Arbeitszeit$]$NIm %D stehen Euch Eure Angestellte..." */
#define TXT_RB_AP_GEHSTOCK 0x2052 /* "Verwendung %u %2s" */
#define TXT_RB_AP_WOHNSITZ 0x2053 /* "Bonus $a für %G" */
#define TXT_RB_AP_ANSCHLAG 0x2054 /* "Anschlag mit %s" */
#define TXT_OZ_UEBERSCHRIFT                                                    \
  0x2055 /* "$Z$[Geschlossen!$]"; the title of the message ai_MayEnterBuilding shows when a building is closed (its texts 0x2056 .. 0x2058 follow) */
#define TXT_OZ_ZU_FRUEH                                                        \
  0x2056 /* "$A$ZIhr seid leider zu früh dran.$N%2N8 %2G hat noch nich..." */
#define TXT_OZ_ZU_SPAET                                                        \
  0x2057 /* "$A$ZEs ist zu spät...$N%2N8 %2G hat bereits geschlossen.$..." */
#define TXT_OZ_ZEITEN 0x2058 /* "$2AGeöffnet von %i bis %i Uhr." */
#define TXT_OZ_ZU_FRUEH_STADT                                                  \
  0x2059 /* "$A$ZIhr seid leider zu früh dran.$N%B %G hat noch nicht g..." */
#define TXT_OZ_ZU_SPAET_STADT                                                  \
  0x205a /* "$A$ZEs ist zu spät...$N%B %G hat bereits geschlossen.$AKo..." */
#define TXT_HTK_UEBERSCHRIFT 0x205b /* "$Z$[Gebäude-Hotkeys$]" */
#define TXT_HTK_NICHT_BELEGT 0x205d /* "Nicht belegt." */
#define TXT_HTK_TASTEN 0x205e       /* "F1" */
#define TXT_HTK_LOESCHEN 0x206a     /* "Löschen" */
#define TXT_HTK_BELEGEN 0x206b      /* "Belegen" */
#define TXT_HINTS_D                                                            \
  0x209c /* "$Y$Z$[Gebäudezustand$]$NKontrolliert regelmäßig den Zusta..."; the 27 tip texts the tips event 0x84 shows (he.c 0x567c00; filled by txt_LoadTextFile) */
#define TXT_MESSAGES_ABLASS                                                    \
  0x20b6 /* "$N$Z$[Ablaß$]$N$8FF%1N3$9FF hat heuer in %E %3G einen Abl..." */
#define TXT_MESSAGES_BEICHTE                                                   \
  0x20ba /* "$N$Z$[Beichte$]$N$8FF%1N3$9FF hat heuer in %E %3G die Bei..." */
#define TXT_MESSAGES_ABSETZUNG                                                 \
  0x20bb /* "$N$Z$[Amtsenthebung$]$N$8FF%1N3$9FF hat heuer Eure Absetz..." */
#define TXT_MESSAGES_DUNKLE_ECKE                                               \
  0x20bc /* "$N$Z$[Dunkle Ecke$]$N$8FF%1N3$9FF hat heuer in %E %3G Inf..." */
#define TXT_MESSAGES_PAMPHLET_KEIN_PLATZ                                       \
  0x20bd /* "$Y$Z$[Schwarzes Brett$]$NLeider kann im Moment kein weite..." */
#define TXT_MESSAGES_PAMPHLET_OPFER                                            \
  0x20be /* "$Y$Z$[Ein Pamphlet wider Euch$]$NDenkt Euch, heuer wurde ..." */
#define TXT_MESSAGES_PAMPHLET_SCHUTZKREUZ                                      \
  0x20bf /* "$Y$Z$[Euer Schutzkreuz zeigt Wirkung$]$NDie frommen Markl..." */
#define TXT_MESSAGES_PAMPHLET_ABGERISSEN                                       \
  0x20c0 /* "$Y$Z$[Schwarzes Brett$]$NDas von Euch wider $8FF%3N3$9FF ..." */
#define TXT_MESSAGES_PREDIGT_OPFER                                             \
  0x20c1 /* "$Y$Z$[Es wird gegen Euch gepredigt$]$NDenkt Euch, gerade ..." */
#define TXT_MESSAGES_PREDIGT_ALLE                                              \
  0x20c2 /* "$Y$Z$[Eine flammende Predigt$]$NIn %b %3G predigte $8FF%1..." */
#define TXT_MESSAGES_PREDIGT_ALLE_REPLACE 0x20c3 /* "der Gottesmann" */
#define TXT_MESSAGES_GESETZ                                                    \
  0x20c5 /* "$N$Z$[Eine Gesetzesänderung$]$2A$B$8FF%1N3$9FF ändert ein..." */
#define TXT_MESSAGES_SPIONAGE                                                  \
  0x20c6 /* "$N$Z$[Spionage$]$N$BEure Spione beobachten $8FF%1N3$9FF b..." */
#define TXT_MESSAGES_PEST_INTRO                                                \
  0x20c7 /* "$A$Z$[Der Schwarze Tod$]$N$BDie Pest ist in der Stadt! Nu..." */
#define TXT_MESSAGES_PEST_EVT                                                  \
  0x20ca /* "$A$Z$[Der Schwarze Tod$]$N$BIn der Nähe eines Eurer Betri..." */
#define TXT_MESSAGES_PEST_OUTRO                                                \
  0x20cd /* "$A$Z$[Der Schwarze Tod$]$N$BDie Pest ist vorbei - feiert ..." */
#define TXT_MESSAGES_PRANGER                                                   \
  0x20d0 /* "Eure Prangerstrafe..."; the AP event name the pillory-punishment event 0x5c registers */
#define TXT_MAILAND 0x37e5             /* "00.00.1400" */
#define TXT_TUTORIAL_MAIN_MENU 0x3f19  /* "Tutorial" */
#define TXT_TUTORIAL_MENU 0x3f1b       /* "Steuerung & Panel" */
#define TXT_TUTORIAL_CHR_NAME 0x3f22   /* "Hans" */
#define TXT_TUTORIAL_MAIN_INTRO 0x3f24 /* "$Z$[Einführung ins Tutorial$]" */
#define TXT_TUTORIAL_MAIN_OUTRO 0x3f27 /* "$Z$[Ausklang des Tutorials$]" */
#define TXT_CHAPTER_1_INTRO 0x3f2a     /* "$[Kapitel 1: Steuerung & Panel$]" */
#define TXT_CHAPTER_1_A_MAIN 0x3f2c    /* "$Z$[Die Kamera$]" */
#define TXT_CHAPTER_1_A_REMIND 0x3f2e  /* "Drückt nun bitte die Taste >N<." */
#define TXT_CHAPTER_1_A_DONE                                                   \
  0x3f2f /* "Bravo! Die Kamera ist wieder nach Norden ausgerichtet." */
#define TXT_CHAPTER_1_C_MAIN 0x3f30 /* "$Z$[Der Stammbaum$]" */
#define TXT_CHAPTER_1_C_AUX                                                    \
  0x3f32 /* "$BWerft nun einen Blick auf die näheren Informationen zu ..." */
#define TXT_CHAPTER_1_C_REMIND                                                 \
  0x3f33 /* "Klickt bitte auf Euer Familienwappen im oberen Panel." */
#define TXT_CHAPTER_1_C_DONE                                                   \
  0x3f34 /* "Gratulation! Nun kennt Ihr Euren Stammbaum." */
#define TXT_CHAPTER_1_D_MAIN 0x3f35 /* "$Z$[Die Privilegien$]" */
#define TXT_CHAPTER_1_D_AUX                                                    \
  0x3f37 /* "$BÖffnet das Privileg $0FF>Eure Berufe<$9FF um diese Aufg..." */
#define TXT_CHAPTER_1_D_REMIND                                                 \
  0x3f38 /* "Klickt bitte auf Euren Namen im oberen Panel." */
#define TXT_CHAPTER_1_D_DONE                                                   \
  0x3f39 /* "Herzlichen Glückwunsch! Ihr wißt nun um Eure Privilegien." */
#define TXT_CHAPTER_1_E_MAIN 0x3f3a /* "$Z$[Der Dynastienvergleich$]" */
#define TXT_CHAPTER_1_E_AUX                                                    \
  0x3f3c /* "$BHaltet die rechte Maustaste auf dem gegnerischen Wappen..." */
#define TXT_CHAPTER_1_E_REMIND                                                 \
  0x3f3d /* "Klickt bitte auf das AP-Symbol im oberen Panel." */
#define TXT_CHAPTER_1_E_DONE                                                   \
  0x3f3e /* "Gut gemacht! Ihr kennt jetzt die Übersicht der Dynastien." */
#define TXT_CHAPTER_1_F_MAIN 0x3f3f /* "$Z$[Die Uhr$]" */
#define TXT_CHAPTER_1_G_MAIN 0x3f41 /* "$Z$[Stadtinformationen$]" */
#define TXT_CHAPTER_1_G_REMIND                                                 \
  0x3f43 /* "Klickt bitte auf das Stadtwappen im rechten Panel." */
#define TXT_CHAPTER_1_G_DONE                                                   \
  0x3f44 /* "Bravo! Es ist immer gut, alles über die Stadt zu wissen." */
#define TXT_CHAPTER_1_H_MAIN 0x3f45 /* "$Z$[Geld und Besitz$]" */
#define TXT_CHAPTER_1_H_REMIND                                                 \
  0x3f47 /* "Klickt bitte auf das Buch im rechten Panel." */
#define TXT_CHAPTER_1_H_DONE                                                   \
  0x3f48 /* "Meinen Glückwunsch! Studiert dieses Buch regelmäßig." */
#define TXT_CHAPTER_1_I_MAIN 0x3f49 /* "$Z$[Der Inventarbeutel$]" */
#define TXT_CHAPTER_1_I_REMIND                                                 \
  0x3f4b /* "Klickt bitte auf den Inventarbeutel im rechten Panel." */
#define TXT_CHAPTER_1_I_DONE                                                   \
  0x3f4c /* "Sehr gut! Euer Inventar ist leer, doch wird es sich bald ..." */
#define TXT_CHAPTER_1_J_MAIN 0x3f4d /* "$Z$[Die 2D-Karte$]" */
#define TXT_CHAPTER_1_J_REMIND                                                 \
  0x3f4f /* "Bitte öffnet die 2D-Karte und wählt den Marktplatz an." */
#define TXT_CHAPTER_1_J_DONE                                                   \
  0x3f50 /* "Herzlichen Glückwunsch! Ihr habt es geschafft!" */
#define TXT_CHAPTER_1_OUTRO 0x3f51  /* "$Z$[Ende von Kapitel 1$]" */
#define TXT_CHAPTER_2_INTRO 0x3f53  /* "$Z$[Kapitel 2: Stadtrundgang$]" */
#define TXT_CHAPTER_2_A_MAIN 0x3f55 /* "$Z$[Der Marktplatz$]" */
#define TXT_CHAPTER_2_A_REMIND                                                 \
  0x3f57 /* "Betretet bitte den Marktplatz und schaut Euch die einzeln..." */
#define TXT_CHAPTER_2_A_DONE                                                   \
  0x3f58 /* "Bravo! Vor Euch breitet sich nun das Warenangebot aus." */
#define TXT_CHAPTER_2_B_MAIN 0x3f59 /* "$Z$[Gebäude-Informationen einholen$]" */
#define TXT_CHAPTER_2_B_REMIND                                                 \
  0x3f5b /* "Betretet nun bitte das Verwaltungshaus." */
#define TXT_CHAPTER_2_B_DONE                                                   \
  0x3f5c /* "Sehr gut! Ihr habt das Verwaltungshaus betreten." */
#define TXT_CHAPTER_2_C_MAIN 0x3f5d /* "$Z$[Das Verwaltungshaus$]" */
#define TXT_CHAPTER_2_C_REMIND                                                 \
  0x3f5f /* "Bitte betretet das Sekretariat des Verwaltungshauses." */
#define TXT_CHAPTER_2_C_DONE                                                   \
  0x3f60 /* "Gratulation! Nun seid Ihr im Sekretariat." */
#define TXT_CHAPTER_2_C1_MAIN 0x3f61 /* "$Z$[Das Sekretariat$]" */
#define TXT_CHAPTER_2_C1_REMIND                                                \
  0x3f63 /* "Verlaßt nun bitte das Verwaltungshaus." */
#define TXT_CHAPTER_2_C1_DONE                                                  \
  0x3f64 /* "Herzlichen Glückwunsch! Ihr habt das Verwaltungshaus verl..." */
#define TXT_CHAPTER_2_D_MAIN 0x3f65 /* "$Z$[Die Mine$]" */
#define TXT_CHAPTER_2_D_REMIND                                                 \
  0x3f67 /* "Bitte sucht nun die Mine auf und schaut Euch ein wenig um." */
#define TXT_CHAPTER_2_D_DONE                                                   \
  0x3f68 /* "Gut gemacht! Jetzt wißt Ihr, wo Eure Rohstoffe herkommen." */
#define TXT_CHAPTER_2_E_MAIN 0x3f69 /* "$Z$[Navigation über >F<-Tasten$]" */
#define TXT_CHAPTER_2_E_REMIND                                                 \
  0x3f6b /* "Sucht nun bitte Euren Wohnsitz auf und betretet ihn." */
#define TXT_CHAPTER_2_E_DONE                                                   \
  0x3f6c /* "Glückwunsch! Kommen wir nun zu Eurem Betrieb..." */
#define TXT_CHAPTER_2_F_MAIN 0x3f6d /* "$Z$[Eure Gießerei$]" */
#define TXT_CHAPTER_2_F_REMIND                                                 \
  0x3f6f /* "Bitte sucht und betretet Eure Gießerei." */
#define TXT_CHAPTER_2_OUTRO 0x3f70  /* "$Z$[Ende von Kapitel 2$]" */
#define TXT_CHAPTER_3_INTRO 0x3f72  /* "$Z$[Kapitel 3: Produktion & Handel$]" */
#define TXT_CHAPTER_3_A_MAIN 0x3f74 /* "$Z$[Das Warenlager$]" */
#define TXT_CHAPTER_3_A_STEP_RIGHT                                             \
  0x3f76 /* "$BLinks seht Ihr die Lagerplätze (Slots) für $0FFRohstoff..." */
#define TXT_CHAPTER_3_A_STEP_LEFT                                              \
  0x3f77 /* "$BRechts befindet sich die Übersicht über den Ausbau des ..." */
#define TXT_CHAPTER_3_A_STEP_TOP                                               \
  0x3f78 /* "$BMit den beiden $0FFSchaltflächen$9FF am unteren Rand de..." */
#define TXT_CHAPTER_3_A_DONE                                                   \
  0x3f79 /* "Verlaßt nun bitte das Lager durch einen Rechtsklick." */
#define TXT_CHAPTER_3_A_REMIND                                                 \
  0x3f7a /* "Öffnet bitte das Warenlager Eurer Gießerei." */
#define TXT_CHAPTER_3_B_MAIN 0x3f7b /* "$Z$[Die Produktion$]" */
#define TXT_CHAPTER_3_B_STEP_RIGHT                                             \
  0x3f7d /* "$BLinks im Produktionsmenü findet Ihr das $0FFLager,$9FF ..." */
#define TXT_CHAPTER_3_B_STEP_LEFT                                              \
  0x3f7e /* "$BRechts findet Ihr die $0FFProdukte,$9FF die Ihr in Eure..." */
#define TXT_CHAPTER_3_B_STEP_AUX                                               \
  0x3f7f /* "$BTeilt nun Eurem Lehrling eine Arbeit zu:$A1. Lehrling i..." */
#define TXT_CHAPTER_3_B_REMIND                                                 \
  0x3f80 /* "Öffnet bitte das Produktionsmenü Eurer Gießerei." */
#define TXT_CHAPTER_3_B_DONE                                                   \
  0x3f81 /* "Gut gemacht! Euer Lehrling hat mit seiner Arbeit begonnen." */
#define TXT_CHAPTER_3_D_MAIN 0x3f82 /* "$Z$[Das Personalbuch$]" */
#define TXT_CHAPTER_3_D_STEP_RIGHT                                             \
  0x3f84 /* "$BLinks findet Ihr die $0FFEinstellungen$9FF für Euer Per..." */
#define TXT_CHAPTER_3_D_STEP_LEFT                                              \
  0x3f85 /* "$BEuer $0FFAnsehen$9FF bei den Angestellten wird durch de..." */
#define TXT_CHAPTER_3_D_STEP_NEXT_LEFT                                         \
  0x3f86 /* "$BBei der Auflistung Eures $0FFFuhrparks$9FF könnt Ihr ei..." */
#define TXT_CHAPTER_3_D_AUX                                                    \
  0x3f87 /* "$BStellt nun einen neuen Lehrling ein:$A1. zweite Seite d..." */
#define TXT_CHAPTER_3_D_REMIND                                                 \
  0x3f88 /* "Öffnet nun bitte das Personalbuch Eurer Gießerei." */
#define TXT_CHAPTER_3_D_DONE                                                   \
  0x3f89 /* "Gratulation! Ihr habt einen weiteren Lehrling eingestellt." */
#define TXT_CHAPTER_3_E_MAIN 0x3f8a /* "$Z$[Das Transportmenü$]" */
#define TXT_CHAPTER_3_E_STEP_RIGHT                                             \
  0x3f8c /* "$BLinks findet Ihr das $0FFLager,$9FF wie Ihr es bereits ..." */
#define TXT_CHAPTER_3_E_STEP_LEFT                                              \
  0x3f8d /* "$BIn der rechten Hälfte des Menüs seht Ihr Euren Karren.$..." */
#define TXT_CHAPTER_3_E_STEP_TOP                                               \
  0x3f8e /* "$BIm unteren Rahmen befinden sich vier Schaltflächen, von..." */
#define TXT_CHAPTER_3_E_STEP_AUX                                               \
  0x3f8f /* "$BVerladet Eure Silberringe auf den Karren und verschickt..." */
#define TXT_CHAPTER_3_E_REMIND                                                 \
  0x3f90 /* "Bitte öffnet nun das Transportmenü Eurer Gießerei." */
#define TXT_CHAPTER_3_E_DONE                                                   \
  0x3f91 /* "Sehr gut! Euer Karren macht sich auf den Weg zum Marktplatz." */
#define TXT_CHAPTER_3_F_MAIN 0x3f92 /* "$Z$[Der Karren ist unterwegs$]" */
#define TXT_CHAPTER_3_G_MAIN 0x3f94 /* "$Z$[Warenhandel$]" */
#define TXT_CHAPTER_3_G_STEP_AUX                                               \
  0x3f96 /* "$BVerkauft Eure Silberringe und kauft dann neues Eisen ei..." */
#define TXT_CHAPTER_3_G_REMIND 0x3f97 /* "Betretet bitte den Marktplatz." */
#define TXT_CHAPTER_3_G_DONE                                                   \
  0x3f98 /* "Glückwunsch! Der Karren bringt das Eisen nun in Eure Gieß..." */
#define TXT_CHAPTER_3_H_MAIN 0x3f99 /* "$Z$[Der Karren ist unterwegs$]" */
#define TXT_CHAPTER_3_I_MAIN 0x3f9b /* "$Z$[Die Transportoption im Panel$]" */
#define TXT_CHAPTER_3_I_STEP_AUX                                               \
  0x3f9d /* "$BVerladet das Eisen aus dem Karren ins Warenlager:$A1. E..." */
#define TXT_CHAPTER_3_I_DONE                                                   \
  0x3f9f /* "Gut gemacht! Nun sehet und staunet, wie einfach Warenhand..." */
#define TXT_CHAPTER_3_OUTRO 0x3fa0 /* "$Z$[Ende von Kapitel 3$]" */
#define TXT_CHAPTER_4_INTRO                                                    \
  0x3fa2 /* "$Z$[Kapitel 4: Gebäudeoptionen & Erweiterungen$]" */
#define TXT_CHAPTER_4_D_MAIN 0x3fa4 /* "$Z$[Erweitern in der Werkstatt$]" */
#define TXT_CHAPTER_4_D_AUX                                                    \
  0x3fa6 /* "$BSucht Euch hier mindestens einen Einrichtungsgegenstand..." */
#define TXT_CHAPTER_4_D_REMIND                                                 \
  0x3fa7 /* "Bitte wählt die Option >Erweitern< in der Werkstatt Eurer..." */
#define TXT_CHAPTER_4_D_DONE                                                   \
  0x3fa8 /* "Sehr gut! Eure Gießerei wird bald besser eingerichtet sein." */
#define TXT_CHAPTER_4_B_MAIN 0x3fa9 /* "$Z$[Gebäudeoptionen der Gießerei$]" */
#define TXT_CHAPTER_4_B_AUX                                                    \
  0x3fab /* "$BNehmt nun unter >Anbauen< wenigstens eine Außen-Erweite..." */
#define TXT_CHAPTER_4_B_REMIND                                                 \
  0x3fac /* "Nehmt in den >Optionen< Eurer Gießerei eine Außen-Erweite..." */
#define TXT_CHAPTER_4_B_DONE                                                   \
  0x3fad /* "Gut! Gerade wertet Ihr Eure Gießerei um eine Außen-Erweit..." */
#define TXT_CHAPTER_4_E_MAIN 0x3fae /* "$Z$[Gebäudeoptionen des Wohnsitzes$]" */
#define TXT_CHAPTER_4_E_AUX                                                    \
  0x3fb0 /* "$BNehmt nun unter >Anbauen< wenigstens eine Außen-Erweite..." */
#define TXT_CHAPTER_4_E_REMIND                                                 \
  0x3fb1 /* "Bitte öffnet die Optionen Eures Wohnsitzes im rechten Panel." */
#define TXT_CHAPTER_4_E_DONE                                                   \
  0x3fb2 /* "Glückwunsch! Soeben habt Ihr dieses Kapitel erfolgreich b..." */
#define TXT_CHAPTER_4_OUTRO 0x3fb3 /* "$Z$[Ende von Kapitel 4$]" */
#define TXT_CHAPTER_5_INTRO 0x3fb5 /* "$Z$[Kapitel 5: Karriere und Politik$]" */
#define TXT_CHAPTER_5_B_MAIN 0x3fb7 /* "$Z$[Talente trainieren$]" */
#define TXT_CHAPTER_5_B_REMIND                                                 \
  0x3fb9 /* "Betretet Euren Wohnsitz und trainiert dort ein Talent." */
#define TXT_CHAPTER_5_B_DONE                                                   \
  0x3fba /* "Trainiert regelmäßig und Ihr werdet bald Meister Eures Fa..." */
#define TXT_CHAPTER_5_C_MAIN 0x3fbb /* "$Z$[Inventar anschaffen$]" */
#define TXT_CHAPTER_5_C_STEP_AUX                                               \
  0x3fbd /* "$BKauft einen Silberring und legt ihn in Euer Inventar:$A..." */
#define TXT_CHAPTER_5_C_REMIND                                                 \
  0x3fbe /* "Bitte kauft einen Silberring und legt ihn in Euer Inventar." */
#define TXT_CHAPTER_5_C_DONE                                                   \
  0x3fbf /* "Gut! Und jetzt kommen wir zum Benutzen des Silberringes." */
#define TXT_CHAPTER_5_C1_MAIN 0x3fc0 /* "$Z$[Gegenstand benutzen$]" */
#define TXT_CHAPTER_5_C1_STEP_AUX                                              \
  0x3fc2 /* "$BBenutzt den Silberring aus Eurem Inventar:$A1. rechte M..." */
#define TXT_CHAPTER_5_C1_REMIND                                                \
  0x3fc3 /* "Benutzt nun bitte den Silberring aus Eurem Inventarbeutel." */
#define TXT_CHAPTER_5_C1_DONE                                                  \
  0x3fc4 /* "Glückwunsch! Das wird Eurer Karriere gewiß förderlich sein." */
#define TXT_CHAPTER_5_D_MAIN 0x3fc5 /* "$Z$[Die Amtsübersicht$]" */
#define TXT_CHAPTER_5_D_REMIND                                                 \
  0x3fc7 /* "Öffnet nun bitte die Amtsübersicht im rechten Panel." */
#define TXT_CHAPTER_5_D_DONE                                                   \
  0x3fc8 /* "Sehr gut! Jetzt kann Eure politische Karriere wohl beginnen." */
#define TXT_CHAPTER_5_E_MAIN 0x3fc9 /* "$Z$[Das Bürgerrecht$]" */
#define TXT_CHAPTER_5_E_REMIND                                                 \
  0x3fcb /* "Erwerbt nun das Bürgerrecht im Sekretariat des Verwaltung..." */
#define TXT_CHAPTER_5_E_DONE                                                   \
  0x3fcc /* "Bravo! Ihr seit nun Bürger der Stadt." */
#define TXT_CHAPTER_5_F_MAIN 0x3fcd /* "$Z$[Amtsberwerbung$]" */
#define TXT_CHAPTER_5_F_REMIND                                                 \
  0x3fcf /* "Bewerbt Euch im Sekretariat des Verwaltungshauses auf ein..." */
#define TXT_CHAPTER_5_F_DONE                                                   \
  0x3fd0 /* "Glückwunsch! Gerade habt Ihr Euren ersten Schritt in die ..." */
#define TXT_CHAPTER_5_G_MAIN 0x3fd1               /* "$Z$[Amtswahl$]" */
#define TXT_TUTORIAL_IDLE 0x3fd3                  /* "$Z$[Aufgabe erfüllt$]" */
#define TXT_GELDLEIHE_GELDWECHSEL_BESITZER 0x3fd6 /* "Zum Geldwechsel" */
#define TXT_ABBRECHNUNG_AP_GEBAEUDE 0x3fd7        /* "Bonus $a für %G" */
#define TXT_ENTFUEHRUNG_AP 0x3fd8 /* "Vertuschung einer Entführung" */
#define TXT_CUTSCENES_NEU_MB_PACHT                                             \
  0x3fd9 /* "$Z$[Pachtversteigerung!$]$NIhr könnt an der Versteigerung..." */
#define TXT_CUT_PLEITE_NET                                                     \
  0x3fda /* "$Z%1N1, Ihr seid hoffnungslos überschuldet!$NIm Mehrspiel..." */
#define TXT_BETRIEBS_PRUEFUNG_NICHT_MOEGELICH                                  \
  0x3fdc /* "$2A$Z$[Betriebsprüfung$]$2ADieses Gebäude wurde in diesem..." */
#define TXT_MEISTER_UEBERSICHT_BUTTONS 0x3fdd /* "Finanzen" */
#define TXT_GFX_OPTIONS_GAMMA_UEBERSCHRIFT 0x3fe0 /* "Gammasettings" */
#define TXT_GFX_OPTIONS_GAMMA_FARBEN 0x3fe5 /* "Rot" */
#define TXT_MISC_STUFF_PIECES 0x3fe8          /* "Stk." */
#define TXT_NEW_FLUCHT                                                         \
  0x3fea /* "$Z$[Nur ein kleiner Gedanke...$]$2A$BWollt Ihr heuer für ..." */
#define TXT_NEW_FLUCHT_EVENT_SPIELER_GELUNGEN                                  \
  0x3feb /* "$Z$[Eure Flucht ist gelungen!$]$2A$BDank Eurer Talente is..." */
#define TXT_NEW_FLUCHT_EVENT_SPIELER_MISSLUNGEN                                \
  0x3fec /* "$Z$[Eure Flucht ist fehlgeschlagen!$]$2A$BMan hat Euren A..." */
#define TXT_NEW_FLUCHT_EVENT_DIEB_GELUNGEN                                     \
  0x3fed /* "$Z$[Ein Ausbruchsversuch!$]$2A$BIhr kocht vor Wut! Eure u..." */
#define TXT_NEW_FLUCHT_EVENT_DIEB_MISSLUNGEN                                   \
  0x3fee /* "$Z$[Ein Ausbruchsversuch!$]$2A$BEure Diebe haben gute Arb..." */
#define TXT_NEW_FLUCHT_CONTACT                                                 \
  0x3fef /* "Ausbrechen"; the hover text of the contact_AUSBRECHEN plate (ai_KidnapContact -> ai_HostageEscape) */
#define TXT_NETWORK_START 0x3ff6 /* "$2A$ZStarte Server ..." */
#define TXT_ATTENTAETER_FEEDBACK_NEG                                           \
  0x3ff7 /* "$A$ZEuer Attentäter führt bereits einen Auftrag aus. Wart..." */
#define TXT_ATTENTAETER_FEEDBACK_BACK                                          \
  0x3ff9 /* "$Z$[Euer Attentäter kehrt zurück$]$2A$BEuer Attentäter is..." */
#define TXT_MN_VERGIFTEN_INFOZEILE 0x3ffa /* "Jemanden vergiften lassen" */
#define TXT_MN_VERGIFTEN_UEBERSCHRIFT                                          \
  0x3ffb /* "$Z$[Jemanden vergiften lassen$]" */
#define TXT_MN_VERGIFTEN_2D_AUSWAHL                                            \
  0x3ffc /* "$ZWen wollt Ihr vergiften lassen?" */
#define TXT_MN_VERGIFTEN_ACTION                                                \
  0x3ffd /* "%s$2A$BDurch das Amt von %b $8FF%3N3$9FF müßt Ihr bereit..." */
#define TXT_MN_VERGIFTEN_ACTION_CHOICE 0x3fff /* "Schwere des Giftes:" */
#define TXT_MN_VERGIFTEN_CMD                                                   \
  0x4003 /* "%ia[Ja, Tod und Verderben!]$A%in[Nein, so weit gehe ich n..." */
#define TXT_MN_VERGIFTEN_EVENT_GELUNGEN                                        \
  0x4004 /* "$Z$[Euer Giftanschlag$]$2A$BDer Attentäter hat Euren Auft..." */
#define TXT_MN_VERGIFTEN_EVENT_MISSLUNGEN                                      \
  0x4005 /* "$Z$[Euer Giftanschlag$]$2A$BDer Attentäter konnte Euren A..." */
#define TXT_MN_VERGIFTEN_EVENT_OPFER_GELUNGEN                                  \
  0x4006 /* "$Z$[Ein feiger Anschlag!$]$2A$BEin Attentäter hat Euch ei..." */
#define TXT_MN_VERGIFTEN_EVENT_OPFER_MISSLUNGEN                                \
  0x400a /* "$Z$[Ein feiger Anschlag!$]$2A$BEin Attentäter hat Euer Es..." */
#define TXT_MN_BEWEISE_FAELSCHEN_INFOZEILE 0x400b /* "Beweise fälschen" */
#define TXT_MN_BEWEISE_FAELSCHEN_UEBERSCHRIFT                                  \
  0x400c /* "$Z$[Beweise fälschen$]" */
#define TXT_MN_BEWEISE_FAELSCHEN_2D_AUSWAHL                                    \
  0x400d /* "$ZGegen wen wollt Ihr Beweise fälschen?" */
#define TXT_MN_BEWEISE_FAELSCHEN_ACTION                                        \
  0x400e /* "%s$2A$BMit was für einer Fälschung wollt Ihr $8FF%1N3$9FF..." */
#define TXT_MN_BEWEISE_FAELSCHEN_ACTION_CHOICE                                 \
  0x4010                                    /* "Schwere des Verbrechens:" */
#define TXT_MN_BEWEISE_FAELSCHEN_CMD 0x4014 /* "%ia[Ja!]$A%in[Nein.]" */
#define TXT_MN_BEWEISE_FAELSCHEN_EVENT                                         \
  0x4019 /* "%s$2A$BAlle auf $8FF%4N3$9FF angesetzte Spione haben soeb..." */
#define TXT_MN_BEWEISE_FAELSCHEN_EVENT_MISSLUNGEN                              \
  0x401a /* "%s$2A$BWegen einiger auffälliger Fehler in den von Euch g..." */
#define TXT_MN_SPIONE_AUSSCHALTEN_INFOZEILE 0x401b /* "Spione ausschalten" */
#define TXT_MN_SPIONE_AUSSCHALTEN_UEBERSCHRIFT                                 \
  0x401c /* "$Z$[Spione ausschalten$]" */
#define TXT_MN_SPIONE_AUSSCHALTEN_ACTION                                       \
  0x401e /* "%s$2A$BGebt an, wie intensiv Euer Attentäter nach gegneri..." */
#define TXT_MN_SPIONE_AUSSCHALTEN_ACTION_CHOICE                                \
  0x4020 /* "Überwachungsqualität:" */
#define TXT_MN_SPIONE_AUSSCHALTEN_CMD                                          \
  0x4024 /* "%ia[Ja - nie wieder Verfolgungswahn!]$A%in[Nein, mich ver..." */
#define TXT_MN_SPIONE_AUSSCHALTEN_EVENT_PLAYER                                 \
  0x4028 /* "$Z$[Ein Spion wurde getötet$]$2ADer von Euch auf $8FF%4N3..." */
#define TXT_MN_SPIONE_AUSSCHALTEN_EVENT_ERFOLG                                 \
  0x4029 /* "$Z$[Ein Spion wurde getötet$]$2AEuer Attentäter konnte ei..." */
#define TXT_MN_SCHLEICHENDE_LAEHMUNG_INFOZEILE                                 \
  0x402a /* "Schleichende Lähmung" */
#define TXT_MN_SCHLEICHENDE_LAEHMUNG_UEBERSCHRIFT                              \
  0x402b /* "$Z$[Schleichende Lähmung$]" */
#define TXT_MN_SCHLEICHENDE_LAEHMUNG_2D_AUSWAHL                                \
  0x402c /* "$ZWen wollt Ihr lähmen?" */
#define TXT_MN_SCHLEICHENDE_LAEHMUNG_ACTION                                    \
  0x402e /* "%s$2A$BFür diesen Auftrag verlangt der Attentäter %T. Ihr..." */
#define TXT_MN_SCHLEICHENDE_LAEHMUNG_CMD                                       \
  0x402f /* "%ia[Ja, hehe!]$A%in[Nein, nie und nimmer!]" */
#define TXT_MN_SCHLEICHENDE_LAEHMUNG_BEREITS_GELAEHMT                          \
  0x4030 /* "%s$2A$B$8FF%1N3$9FF ist bereits Opfer eines Anschlags mit..." */
#define TXT_MN_SCHLEICHENDE_LAEHMUNG_EVENT_ERFOLG                              \
  0x4031 /* "$Z$[Euer Giftanschlag$]$2A$BDer Attentäter hat seinen Auf..." */
#define TXT_MN_SCHLEICHENDE_LAEHMUNG_EVENT_MISSERFOLG                          \
  0x4032 /* "$Z$[Euer Giftanschlag$]$2A$BDer Attentäter konnte seinen ..." */
#define TXT_MN_SCHLEICHENDE_LAEHMUNG_EVENT_OPFER_ERFOLG                        \
  0x4033 /* "$Z$[Ein feiger Anschlag!$]$2A$BEin gedungener Attentäter ..." */
#define TXT_MN_SCHLEICHENDE_LAEHMUNG_EVENT_OPFER_MISSERFOLG                    \
  0x4034 /* "$Z$[Ein feiger Anschlag!$]$2A$BEin gedungener Attentäter ..." */
#define TXT_MN_SCHLEICHENDE_LAEHMUNG_EVENT_OPFER_ENDE                          \
  0x4035 /* "$Z$[Eure Vergiftung endet!$]$2A$BDas Lähmungsgift, mit de..." */
#define TXT_MN_SCHLEICHENDE_LAEHMUNG_EVENT_TAETER_ENDE                         \
  0x4036 /* "$Z$[Euer Giftanschlag!$]$2A$BDas Lähmungsgift, mit welche..." */
#define TXT_MN_ALCHIMISTENVERTRAG_INFOZEILE 0x4037 /* "Alchimistenvertrag" */
#define TXT_MN_ALCHIMISTENVERTRAG_UEBERSCHRIFT                                 \
  0x4039 /* "$Z$[Alchimistenvertrag$]" */
#define TXT_MN_ALCHIMISTENVERTRAG_PRAEMIE                                      \
  0x403a /* "$Z$[Prämie zahlen$]$N$BWieviel Geld wollt Ihr %E %3s als ..." */
#define TXT_MN_ALCHIMISTENVERTRAG_ENTLASSEN                                    \
  0x403d /* "$Z$[Entlassen$]$N$A$BWollt Ihr %E %4s wirklich entlassen?..." */
#define TXT_MN_ALCHIMISTENVERTRAG_GESUCH 0x403f /* "Alter: %i" */
#define TXT_MN_ALCHIMISTENVERTRAG_EMPLOY 0x4042 /* "Einstellen" */
#define TXT_MN_ALCHIMISTENVERTRAG_EINSTELLEN                                   \
  0x4044 /* "$A$BWollt Ihr >%s %s< in Eure Dienste nehmen?$N%ia[Ja, au..." */
#define TXT_MN_ALCHIMISTENVERTRAG_STUDY_SKILL                                  \
  0x4045 /* "$Z$[%s verbessern$]$N" */
#define TXT_MN_ALCHIMISTENVERTRAG_MISC                                         \
  0x4048 /* "$N$ZIhr habt bereits einen Alchimisten unter Vertrag." */
#define TXT_MN_ALCHIMISTENVERTRAG_CMD_FIRE 0x4049 /* "%ia[Entlassen]$A" */
#define TXT_MN_ALCHIMISTENVERTRAG_NOT_POSSIBLE                                 \
  0x404a /* "$ZZur Zeit hält sich kein Alchimist in %s auf, den Ihr ei..." */
#define TXT_AHM_STATUS 0x404b                 /* "Rezept erfinden" */
#define TXT_MN_REZEPTBUCH_INFOZEILE 0x404e    /* "Rezeptbuch" */
#define TXT_MN_REZEPTBUCH_UEBERSCHRIFT 0x404f /* "$Z$[Rezeptbuch$]" */
#define TXT_MN_REZEPTBUCH_KEINE_REZEPTE                                        \
  0x4050 /* "$2A$ZEs befinden sich leider keine Rezepturen in Eurem Be..." */
#define TXT_MN_REZEPTBUCH_CMD 0x4053 /* "Erfinden" */
#define TXT_MN_KANONE_INFO 0x405d    /* "Mit Kanone schießen" */
#define TXT_MN_KANONE_BALKEN 0x405e  /* "Windstärke" */
#define TXT_MN_KANONE_TYPES 0x4061   /* "Kaliber" */
#define TXT_MN_KANONE_CALIBER 0x4063 /* "15 Pfünder" */
#define TXT_MN_KANONE_COSTS 0x4068   /* "Beschußkosten:" */
#define TXT_MN_KANONE_FEEDBACK                                                 \
  0x406c /* "$ZGetroffen! %B %G wurde %s beschädigt." */
#define TXT_MN_KANONE_FEEDBACK_OPFER                                           \
  0x4070 /* "$Z$[Ihr wurdet beschossen!$]$2A%E %1G ist durch eine Kano..." */
#define TXT_MN_KANONE_DAMAGE 0x4071 /* "leicht" */
#define TXT_NEV_DOMIZIL_ALCHIMIST_ATTR_VERBESSERT                              \
  0x4074 /* "$A$Z$[Euer Alchimist hat sich verbessert!$]$N$B%s %s konn..." */
#define TXT_NEV_DOMIZIL_ALCHIMIST_REZ_VERBESSERT                               \
  0x4075 /* "$A$Z$[Euer Alchimist hat sich verbessert!$]$N$BNach lange..." */
#define TXT_NEV_DOMIZIL_ALCHIMIST_ERFUNDEN                                     \
  0x4077 /* "$A$Z$[Euer Alchimist hatte Erfolg!$]$N$B%s %s hat eine ne..." */
#define TXT_NEV_DOMIZIL_ALCHIMIST_WUT_GEB_SCHADEN                              \
  0x407a /* "$Z$[Euer Alchimist tobt vor Wut!$]$N$B%s %s ist so wütend..." */
#define TXT_NEV_DOMIZIL_ALCHIMIST_WUT_VERLETZUNG                               \
  0x407b /* "$Z$[Euer Alchimist tobt vor Wut!$]$N$B%s %s ist so wütend..." */
#define TXT_NEV_DOMIZIL_ALCHIMIST_WUT_RAUM_RANDALE                             \
  0x407c /* "$Z$[Euer Alchimist tobt vor Wut!$]$N$B%s %s ist so wütend..." */
#define TXT_NEV_DOMIZIL_ALCHIMIST_WUT_RAUM_RANDALE_ACTION                      \
  0x407d /* "$Z$[Völliges Chaos!$]$N$B%E %s hat bei seinem letzten Wut..." */
#define TXT_NEV_DOMIZIL_ALCHIMIST_WUT_RAUM_RANDALE_CMD                         \
  0x407e /* "%ia[Ja, es muß wohl sein!]$A%in[Nein, ich habe wichtigere..." */
#define TXT_NEV_DOMIZIL_ALCHIMIST_WUT_REZEPT_VERLUST                           \
  0x407f /* "$Z$[Euer Alchimist tobt vor Wut!$]$N$B%s %s ist so wütend..." */
#define TXT_NEV_DOMIZIL_ALCHIMIST_TOT                                          \
  0x4080 /* "$A$Z$[Euer Alchimist verstirbt!$]$N$B%s %s ist heuer im A..." */
#define TXT_FRIEDHOF_NIEMAND_SELEKTIERT                                        \
  0x4093 /* "$ZIhr müßt erst einen Gehilfen selektieren." */
#define TXT_MN_HEIMSUCHUNG_INFOZEILE 0x4094 /* "Jemanden erschrecken lassen" */
#define TXT_MN_HEIMSUCHUNG_2D_AUSWAHL                                          \
  0x4095 /* "$ZWen wollt Ihr heimsuchen lassen?" */
#define TXT_MN_HEIMSUCHUNG_BEREITS_ERSCHRECKT                                  \
  0x4096 /* "$N$[Genug ist genug!$]$NDie >Heimsuchung< gegen $8FF%4N3$..." */
#define TXT_MN_HEIMSUCHUNG_UEBERSCHRIFT 0x4097 /* "$Z$[Heimsuchung$]" */
#define TXT_MN_HEIMSUCHUNG_MENUE                                               \
  0x4098 /* "%s$N$BWollt Ihr einen Plagegeist ausschicken, um $8FF%1N3..." */
#define TXT_MN_HEIMSUCHUNG_CMD                                                 \
  0x4099 /* "%ia[Das sollte genügen, hehe!]$A%in[Nein, lieber doch nic..." */
#define TXT_MN_HEIMSUCHUNG_FEEDBACK                                            \
  0x409a /* "$ADer Plagegeist macht sich auf, Euren Auftrag zu erfüllen." */
#define TXT_MN_HEIMSUCHUNG_EVENT_OPFER                                         \
  0x409b /* "$Z$[Ein namenloser Schrecken...$]$N$B%s$A$BWährend sie di..." */
#define TXT_MN_HEIMSUCHUNG_EVENT_OPFER_UMSTAND                                 \
  0x409c /* "Als Ihr auf dem Abort Euer Geschäft abwickeln wollt, ersc..." */
#define TXT_MN_HEIMSUCHUNG_FEEDBACK_OPFER                                      \
  0x409f /* "$A$ZMit einem Schaudern erinnert Ihr Euch an die drohende..." */
#define TXT_MN_ALTERN_LASSEN_INFOZEILE 0x40a0 /* "Jemanden altern lassen" */
#define TXT_MN_ALTERN_LASSEN_2D_AUSWAHL                                        \
  0x40a1 /* "$ZWen wollt Ihr altern lassen?" */
#define TXT_MN_ALTERN_LASSEN_BEREITS_ALTERN_LASSEN                             \
  0x40a2 /* "$N$[Genug ist genug!$]$NIhr habt $8FF%4N3$9FF in dieser R..." */
#define TXT_MN_ALTERN_LASSEN_UEBERSCHRIFT                                      \
  0x40a3 /* "$Z$[Hauch des Verfalls$]" */
#define TXT_MN_ALTERN_LASSEN_ACTION                                            \
  0x40a4 /* "%s$N$BWollt Ihr $8FF%1N3$9FF wirklich den >Hauch des Verf..." */
#define TXT_MN_ALTERN_LASSEN_CMD                                               \
  0x40a5 /* "%ia[Ja, ich will es so!]$A%in[Nein, das ist unchristlich!]" */
#define TXT_MN_ALTERN_LASSEN_FEEDBACK                                          \
  0x40a7 /* "$A$Z%1N4 macht sich murrend auf den Weg, Euren Auftrag zu..." */
#define TXT_MN_ALTERN_LASSEN_EVENT_OPFER                                       \
  0x40a8 /* "$Z$[Das Alter holt Euch ein...$]$2AAuf dem Heimweg werdet..." */
#define TXT_MN_ALTERN_LASSEN_EVENT_OPFER_ALTER                                 \
  0x40a9 /* "Haut ein wenig gealtert ist und Eure Gesichtszüge erste F..." */
#define TXT_MN_ALTERN_LASSEN_EVENT_OPFER_ABWEHR                                \
  0x40ac /* "$Z$[Eine gruselige Begegnung...$]$2ABei einem Spaziergang..." */
#define TXT_MN_ALTERN_LASSEN_EVENT_ERFOLG                                      \
  0x40ad /* "%s$N$B%1N4 kehrt in %E %3G zurück. Am freudigen Grunzen u..." */
#define TXT_MN_ALTERN_LASSEN_EVENT_ERFOLG_SELBST                               \
  0x40ae /* "$AIhr stellt aber auch fest, daß %E %s ebenfalls ein Opfe..." */
#define TXT_MN_ALTERN_LASSEN_EVENT_MISSERFOLG                                  \
  0x40af /* "%s$N$B%1N4 kehrt in %E %3G zurück, traut sich jedoch nich..." */
#define TXT_MN_NEBEL_DES_GRAUENS_INFOZEILE                                     \
  0x40b4 /* "Nebel des Grauens losschicken" */
#define TXT_MN_NEBEL_DES_GRAUENS_UEBERSCHRIFT                                  \
  0x40b6 /* "$Z$[Nebel des Grauens$]" */
#define TXT_MN_NEBEL_DES_GRAUENS_MENUE                                         \
  0x40b7 /* "%s$N$BIhr habt $8FF%2N3$9FF %1G ausgewählt. Nehmt nun die..." */
#define TXT_MN_NEBEL_DES_GRAUENS_CMD                                           \
  0x40be /* "%ia[Ja, vernebelt das Pack!]$A%in[Nein, es ist dunstig ge..." */
#define TXT_MN_NEBEL_DES_GRAUENS_CHOICE_RADIUSLABEL 0x40bf /* "Radius" */
#define TXT_MN_NEBEL_DES_GRAUENS_CHOICE_RADIUS 0x40c0      /* "Klein" */
#define TXT_MN_NEBEL_DES_GRAUENS_CHOICE_INTENSITAETLABEL                       \
  0x40c3                                                   /* "Intensität" */
#define TXT_MN_NEBEL_DES_GRAUENS_CHOICE_INTENSITAET 0x40c4 /* "Niedrig" */
#define TXT_MN_NEBEL_DES_GRAUENS_EVENT_NOT_READY                               \
  0x40c8 /* "%s$NLauft, Bürger lauft! Ein grausliger Daimon ist in der..." */
#define TXT_MN_SEANCE_UEBERSCHRIFT 0x40cc /* "$Z$[Seance$]" */
#define TXT_MN_SEANCE_BEREITS_ANGEWENDET                                       \
  0x40cd /* "$BIhr habt in dieser Runde bereits einmal einen Geist um ..." */
#define TXT_MN_SEANCE_MENUE                                                    \
  0x40ce /* "%s$N$BWählt die Art des >Gefallens<, den Ihr erbitten möc..." */
#define TXT_MN_SEANCE_CMD 0x40cf /* "%ia[Informationen für %a]$A" */
#define TXT_MN_SEANCE_FAILED                                                   \
  0x40d3 /* "%s$N$BDer Geist erscheint zwar, doch ist er nicht bereit,..." */
#define TXT_MN_SEANCE_FEEDBACK                                                 \
  0x40d4 /* "$BLeider könnt Ihr erst wieder im %D eine Seance abhalten..." */
#define TXT_MN_SEANCE_SEANCE_1_RES                                             \
  0x40ef /* "%s$N$BIhr habt Glück, der Geist verschafft Euch Informati..." */
#define TXT_MN_SEANCE_SEANCE_2_RES                                             \
  0x40f1 /* "%s$N$BDer >Pakt mit dem Teufel< ist beschlossene Sache.$A..." */
#define TXT_MN_SEANCE_SEANCE_3_RES                                             \
  0x40f2 /* "%s$N$BDer Geist überreicht Euch eine uralte Schatzkarte. ..." */
#define TXT_MN_VERSICHERUNG_INFOZEILE 0x40f4    /* "Pakt mit dem Tod" */
#define TXT_MN_VERSICHERUNG_UEBERSCHRIFT 0x40f5 /* "$Z$[Pakt mit dem Tod$]" */
#define TXT_MN_VERSICHERUNG_MENUE                                              \
  0x40f6 /* "%s$N$BWählt einen Eurer %S aus. Dieser wird sich aufmache..." */
#define TXT_MN_VERSICHERUNG_CMD                                                \
  0x40f7 /* "%ia[Ja, die Zeit ist reif!]$A%in[Nein, noch nicht...]" */
#define TXT_MN_VERSICHERUNG_TOT                                                \
  0x40fb /* "%s$N%1N1, Ihr liegt im Sterben. Möchtet Ihr nun Gebrauch ..." */
#define TXT_MN_VERSICHERUNG_TOT_AUTOMATISCH                                    \
  0x40fc /* "%s$N%1N1, Ihr liegt im Sterben. Daher macht Ihr kurzerhan..." */
#define TXT_MN_UI_VERSICHERUNG                                                 \
  0x40fd /* "$Z$[Pakt mit dem Tod$]$N$8FF%1N3$9FF bietet Euch einen Ve..." */
#define TXT_MN_EVT_VERSICHERUNG                                                \
  0x40fe /* "$Z$[Pakt mit dem Tod$]$N$8FF%1N3$9FF kauft eine Versicher..." */
#define TXT_MN_GRAVES_FORRENT 0x4100         /* "%B %s ist nicht vermietet." */
#define TXT_MN_GRAVES_OWNER 0x4101           /* "Vermietet an:" */
#define TXT_MN_GRAVES_PAIDUNTIL 0x4102       /* "Vermietet bis:" */
#define TXT_MN_GRAVES_STATUS 0x4103          /* "Zustand:" */
#define TXT_MN_LIEGEPLAN_INFOZEILE 0x4104    /* "Liegeplan" */
#define TXT_MN_LIEGEPLAN_UEBERSCHRIFT 0x4106 /* "$Z$[Liegeplan$]" */
#define TXT_MN_LIEGEPLAN_MIETEN_HEAD 0x4108  /* "$Z$[Ein Grab anmieten$]" */
#define TXT_MN_LIEGEPLAN_MIETEN_MENUE1                                         \
  0x410a /* "%s$N$BMietet Euch rechtzeitig ein Grab an, damit Euer Lei..." */
#define TXT_MN_LIEGEPLAN_MIETEN_MENUE2                                         \
  0x410b /* "%s$N$BFür das Anmieten %b %2s müßt Ihr %T bezahlen. Die M..." */
#define TXT_MN_LIEGEPLAN_MIETEN_MENUE3                                         \
  0x410c /* "%s$N$BAls Besitzer %b %2G könnt Ihr Euch %b %4s kostenlos..." */
#define TXT_MN_LIEGEPLAN_MIETEN_CMD 0x410d    /* "%ia[Ja!]$A%in[Nein.]" */
#define TXT_MN_LIEGEPLAN_LOESCHEN_HEAD 0x410e /* "$Z$[Grab abstoßen$]" */
#define TXT_MN_LIEGEPLAN_LOESCHEN_FEEDBACK                                     \
  0x410f /* "%s$N$BWollt Ihr die Ruhestatt Eurer Dynastie wirklich abs..." */
#define TXT_MN_LIEGEPLAN_LOESCHEN_CMD 0x4111  /* "%ia[Ja!]$A%in[Nein.]" */
#define TXT_MN_LIEGEPLAN_UMBETTEN_HEAD 0x4112 /* "$Z$[Umbetten$]" */
#define TXT_MN_LIEGEPLAN_UMBETTEN_MENUE1                                       \
  0x4113 /* "%s$N$BWählt eine Grabkategorie für Euer Familiengrab aus." */
#define TXT_MN_LIEGEPLAN_UMBETTEN_MENUE2                                       \
  0x4114 /* "%s$N$BWollt Ihr die Ruhestatt Eurer Dynastie in %u %4s ve..." */
#define TXT_MN_LIEGEPLAN_UMBETTEN_MENUE3                                       \
  0x4115 /* "%s$N$BAls Besitzer %b %2G könnt Ihr die Ruhestatt Eurer D..." */
#define TXT_MN_LIEGEPLAN_UMBETTEN_CMD 0x4116 /* "%ia[Ja!]$A%in[Nein.]" */
#define TXT_MN_LIEGEPLAN_BUTTONBAR 0x4117    /* "Grab mieten" */
#define TXT_MN_LIEGEPLAN_GRAEBER_BELEGT                                        \
  0x411b /* "%s$NLeider sind zur Zeit alle %S belegt." */
#define TXT_MN_RENT_LONGER                                                     \
  0x411c /* "$Z$[Grabmiete$]$N$BDie Miete für Euer Familiengrab läuft ..." */
#define TXT_MN_GRABPFLEGE_INFOZEILE 0x411d    /* "Grabpflege" */
#define TXT_MN_GRABPFLEGE_UEBERSCHRIFT 0x411e /* "$Z$[Grabpflege$]" */
#define TXT_MN_GRABPFLEGE_IN_PROGRESS                                          \
  0x411f /* "$ZDiese Grabstätte wird bereits gepflegt..." */
#define TXT_MN_GRABPFLEGE_MENUE                                                \
  0x4120 /* "%s$N$BSoll sich einer %E %2S nützlich machen und diese >S..." */
#define TXT_MN_GRABPFLEGE_CMD                                                  \
  0x4121 /* "%ia[Ja, es riecht schon!]$A%in[Nein, das hat Zeit...]" */
#define TXT_MN_GRABPFLEGE_EVENT_ENDE                                           \
  0x4126 /* "$A$Z%s$N$B%1N4 aus %E %3G ist mit der Grabpflege fertig." */
#define TXT_MN_ZUTATEN_SUCHEN_INFOZEILE 0x4127    /* "Knochen suchen" */
#define TXT_MN_ZUTATEN_SUCHEN_UEBERSCHRIFT 0x4128 /* "$Z$[Knochen suchen$]" */
#define TXT_MN_ZUTATEN_SUCHEN_SUCHEN 0x4129       /* "1 %s sucht %s" */
#define TXT_MN_ZUTATEN_SUCHEN_EVENT_GEFUNDEN                                   \
  0x412c /* "$A%s$N$BEiner %E %2S ist in die Kapelle %E %2G zurückgeke..." */
#define TXT_MN_ZUTATEN_SUCHEN_EVENT_GEFUNDEN_KEIN_PLATZ                        \
  0x412f /* "$A%s$N$BEiner %E %2S ist in die Kapelle %E %2G zurückgeke..." */
#define TXT_MN_GEHILFEN_ERSCHAFFEN_INFOZEILE 0x4130 /* "Gehilfen erschaffen" */
#define TXT_MN_GEHILFEN_ERSCHAFFEN_UEBERSCHRIFT                                \
  0x4131 /* "$Z$[Gehilfen erschaffen$]" */
#define TXT_MN_GEHILFEN_ERSCHAFFEN_MENUE                                       \
  0x4132 /* "%s$N$BWollt Ihr Euch einen neuen %4s erschaffen?$NBedenkt..." */
#define TXT_MN_GEHILFEN_ERSCHAFFEN_CMD                                         \
  0x4133 /* "%ia[Ja, ich brauche Hilfe!]$A%in[Nein!]" */
#define TXT_MN_GEHILFEN_ERSCHAFFEN_FEEDBACK                                    \
  0x4135 /* "$B$2AIhr habt bereits %i %S in %E %3G. Für weitere ist le..." */
#define TXT_MN_GEHILFEN_VERBESSERN_INFOZEILE 0x4137 /* "Gehilfen verbessern" */
#define TXT_MN_GEHILFEN_VERBESSERN_UEBERSCHRIFT                                \
  0x4138 /* "$Z$[Gehilfen verbessern$]" */
#define TXT_MN_GEHILFEN_VERBESSERN_MENUE                                       \
  0x4139 /* "$N$BWählt einen Eurer %2S zum Verbessern im Talent...$N%i..." */
#define TXT_MN_GEHILFEN_VERBESSERN_ACTION                                      \
  0x413a /* "$Z$[Gehilfen verbessern$]$N$BWollt Ihr %1N3 auf den Exper..." */
#define TXT_MN_GEHILFEN_VERBESSERN_FEEDBACK                                    \
  0x413b /* "$Z$2AIhr könnt die Eigenschaften Eurer Gehilfen nur im He..." */
#define TXT_MN_GEHILFENBUCH_UEBERSCHRIFT 0x413d /* "$Z$[Gehilfenbuch$]" */
#define TXT_MN_GEHILFENBUCH_OPTIONEN_PRAEMIE                                   \
  0x413e /* "%it[Gehilfen füttern.]" */
#define TXT_MN_GEHILFENBUCH_OPTIONEN_EINSCHLAEFERN                             \
  0x413f /* "%it[%1N4 einschläfern!]" */
#define TXT_MN_GEHILFENBUCH_OPTIONEN_EINSCHLAEFERN_FEEDBACK                    \
  0x4140 /* "$AWollt Ihr %1N4 wirklich einschläfern?$N%ia[Ja!]$A%in[Ne..." */
#define TXT_MN_GEHILFENBUCH_PRAEMIE                                            \
  0x4141 /* "$Z$[Gehilfen füttern$]$NWollt Ihr Eure Gehilfen für$A$2>%..." */
#define TXT_MN_GEHILFENBUCH_PRAEMIE_FEEDBACK                                   \
  0x4142 /* "$2A$ZEure Gehilfen freuen sich über das Ungeziefer und we..." */
#define TXT_MN_GEHILFENBUCH_SEITE 0x4143 /* "Seite" */
#define TXT_NEV_GEHILFE_UNFALL                                                 \
  0x4149 /* "$A$Z$[Ein Unfall!$]$N$B%1N4 aus %E %3G hat sich verletzt...." */
#define TXT_NEV_GEHILFE_TOT                                                    \
  0x414a /* "$A$Z$[Eine Kreatur verstirbt!$]$N$B%1N4 aus %E %3G ist le..." */
#define TXT_NEV_GEHILFE_DIEBSTAHL                                              \
  0x414b /* "$A$Z$[Eine wertvolle Ware geht zu Bruch$]$N$B%U %E %2S ha..." */
#define TXT_NEV_GEHILFE_PRUEGEL 0x414c /* "%1N3 eine verpassen..." */
#define TXT_NEV_GRAB_ANGEMIETET                                                \
  0x414e /* "$A$Z$[Ein Grab wurde angemietet!$]$N$B$8FF%1N3$9FF hat in..." */
#define TXT_NEV_GRAB_RENT_LONGER                                               \
  0x414f /* "$A$Z$[Verlängerung der Grabmiete!$]$N$B$8FF%1N3$9FF hat i..." */
#define TXT_NEV_GRAB_RENT_NO                                                   \
  0x4150 /* "$A$Z$[Grabmiete!$]$N$B$8FF%1N3$9FF hat in %E %3G die Miet..." */
#define TXT_NEV_GRAB_RENT_LONGER_COMMON                                        \
  0x4151 /* "$A$Z$[Verlängerung der Grabmiete!$]$N$BIn %E %3G wurde di..." */
#define TXT_NEV_GRAB_ZUSTAND                                                   \
  0x4154 /* "$A$Z$[Mangelnde Grabpflege!$]$N$BMan ist empört über den ..." */
#define TXT_HILFE_CONTACT_PRODUKTION_FRIEDHOFSKAPELLE 0x4155 /* "Herstellung" */
#define TXT_HILFE_CONTACT_SEANCE 0x4169 /* "Mit Verstorbenen sprechen" */
#define TXT_AHM 0x4171 /* "Alchimist" */
#define TXT_AHM_ATTRIBNAME 0x4172       /* "Kreativität" */
#define TXT_AHM_ATTRIBTEXT                                                     \
  0x4176 /* "$ZDieses Talent gibt an, wie lange der Alchimist braucht,..." */
#define TXT_AHM_VN_BEGIN 0x417a    /* "Arminius" */
#define TXT_AHM_NN_BEGIN 0x4193    /* "der Quacksalber" */
#define TXT_AHM_ACTION_NULL 0x41ac /* "" */
#define TXT_AHM_REZEPTE_VOLL                                                   \
  0x41b0 /* "$ZDas >Wissen< Eures Alchimisten ist ausgeschöpft - er ka..." */
#define TXT_MN_BLUTRACHE_INFOZEILE 0x41b1    /* "Blutrache" */
#define TXT_MN_BLUTRACHE_UEBERSCHRIFT 0x41b2 /* "$Z$[Blutrache$]" */
#define TXT_MN_BLUTRACHE_BEREITS_ANGEWENDET                                    \
  0x41b3 /* "$BIhr habt in dieser Runde bereits einmal eine Blutrache ..." */
#define TXT_MN_BLUTRACHE_2D_AUSWAHL_OPFER                                      \
  0x41b4 /* "$ZAuf wen soll die Blutrache abzielen?" */
#define TXT_MN_BLUTRACHE_APCOST 0x41b6 /* "$ZDiese Aktion kostet Euch %a." */
#define TXT_MN_BLUTRACHE_CMD 0x41b7    /* "Die Blutrache anzetteln" */
#define TXT_MN_BLUTRACHE_EVENT                                                 \
  0x41b9 /* "%s$2A$BGerade habt Ihr eine schlimme Blutfehde in Gang ge..." */
#define TXT_MN_BLUTRACHE_EVENT_OPFER                                           \
  0x41ba /* "$Z$[Eine Blutfehde$]$2A$BIhr werdet das Opfer einer schli..." */
#define TXT_MN_BLUTRACHE_EVENT_TAETER                                          \
  0x41bf /* "$Z$[Eine Blutfehde$]$2A$BMan trägt Euch zu, $8FF%1N3$9FF ..." */
#define TXT_MN_FLUCH_WIRKEN_INFOZEILE 0x41c0 /* "Jemanden verfluchen lassen" */
#define TXT_MN_FLUCH_WIRKEN_UEBERSCHRIFT                                       \
  0x41c1 /* "$Z$[Jemanden verfluchen lassen$]" */
#define TXT_MN_FLUCH_WIRKEN_BEREITS_ANGEWENDET                                 \
  0x41c2 /* "$BIhr habt in dieser Runde bereits jemanden verfluchen la..." */
#define TXT_MN_FLUCH_WIRKEN_2D_AUSWAHL                                         \
  0x41c3 /* "$ZWen wollt Ihr verfluchen lassen?" */
#define TXT_MN_FLUCH_WIRKEN_FLUECHE_HEAD 0x41c4   /* "Fluch der Sieche" */
#define TXT_MN_FLUCH_WIRKEN_FLUECHE_SLIDER 0x41ca /* "Siechtum" */
#define TXT_MN_FLUCH_WIRKEN_FLUECHE_TEXT                                       \
  0x41d0 /* "Durch diesen Fluch erleidet $8FF%1N3$9FF eine Krankheit." */
#define TXT_MN_FLUCH_WIRKEN_FLUCH_MENUE                                        \
  0x41d6 /* "$Z%s$N%s$A%s$N$BBedenkt, daß die Geister später noch eine..." */
#define TXT_MN_FLUCH_WIRKEN_CMD_FLUCH 0x41d8 /* "Ja, Pech und Verderben!" */
#define TXT_MN_FLUCH_WIRKEN_EVENT                                              \
  0x41da /* "$N$BGerade habt Ihr jemanden verfluchen lassen. Betet zu ..." */
#define TXT_MN_FLUCH_WIRKEN_EVENT_TRIBUT                                       \
  0x41db /* "$Z$[Die Geister fordern Tribut!$]$2A$BIm Traume erscheint..." */
#define TXT_MN_FLUCH_WIRKEN_EVENT_OPFER                                        \
  0x41dc /* "$Z$[Ihr wurdet verflucht!$]$2A$B%s" */
#define TXT_MN_FLUCH_WIRKEN_EVENT_OPFER_FLUCH                                  \
  0x41de /* "Durch üble Hexerei seid Ihr krank geworden - %s..." */
#define TXT_MN_BETTELN_INFOZEILE 0x41e5    /* "Betteln gehen" */
#define TXT_MN_BETTELN_UEBERSCHRIFT 0x41e6 /* "$Z$[Betteln gehen$]" */
#define TXT_MN_BETTELN_MENUE                                                   \
  0x41e7 /* "%s$2A$BWählt die Gaukler aus, die Ihr zum Betteln ausschi..." */
#define TXT_MN_BETTELN_CMD 0x41e8 /* "Ja, geht los" */
#define TXT_MN_BETTELN_NIEMAND_SELEKTIERT                                      \
  0x41ea /* "$ZZum Betteln müßt Ihr mindestens einen Gaukler auswählen..." */
#define TXT_MN_BETTELN_AUSBEUTE                                                \
  0x41f0 /* "$Z$[Eure Bettler kehren heim$]$2A$BDie Gaukler aus %E %3G..." */
#define TXT_MN_BETTELN_AUSBEUTE_OBJ 0x41f1    /* " und überreichen Euch %T" */
#define TXT_MN_THEATERSTUECK_INFOZEILE 0x41f3 /* "Theaterstück vorbereiten" */
#define TXT_MN_THEATERSTUECK_UEBERSCHRIFT                                      \
  0x41f4 /* "$Z$[Theaterstück vorbereiten$]" */
#define TXT_MN_THEATERSTUECK_MENUE                                             \
  0x41f5 /* "%s$2A$BFür das Beaufsichtigen der Proben für das Theaters..." */
#define TXT_MN_THEATERSTUECK_CMD 0x41f6 /* "Ja, so soll es sein!" */
#define TXT_MN_THEATERSTUECK_BEREITS_ANGEWENDET                                \
  0x41f8 /* "%s$2ADie Proben für das nächste Theaterstück$N>%s<$Nim %D..." */
#define TXT_MN_THEATERSTUECK_ABRECHNUNG                                        \
  0x41fa /* "$Z$[Euer Theaterstück$]$2ADie Theateraufführung in %E %3G..." */
#define TXT_MN_THEATERSTUECK_HEAD 0x41fb /* "Ich kenn' sechs Flüche" */
#define TXT_MN_THEATERSTUECK_BEGINNT                                           \
  0x4205 /* "$Z$[Euer Theaterstück$]$2ADie Theateraufführung in %E %3G..." */
#define TXT_MN_EHRERBIETUNG_INFOZEILE 0x4206    /* "Ehrerbietung" */
#define TXT_MN_EHRERBIETUNG_UEBERSCHRIFT 0x4207 /* "$Z$[Ehrerbietung$]" */
#define TXT_MN_EHRERBIETUNG_BEREITS_ANGEWENDET                                 \
  0x4208 /* "$BIhr habt in dieser Runde bereits eine Ehrerbietung erwi..." */
#define TXT_MN_EHRERBIETUNG_2D_AUSWAHL                                         \
  0x4209 /* "$ZWem wollt Ihr eine Ehrerbietung erweisen?" */
#define TXT_MN_EHRERBIETUNG_ACTION                                             \
  0x420a /* "%s$2A$BIhr könnt $8FF%3N3$9FF nach alter Sitte eine Ehrer..." */
#define TXT_MN_EHRERBIETUNG_CMD 0x420c /* "Ja, man soll mich lieben!" */
#define TXT_MN_EHRERBIETUNG_EVENT_OPFER                                        \
  0x420e /* "$Z$[Eine Ehrerbietung$]$2A$B$8FF%1N3$9FF hat Euch nach al..." */
#define TXT_MN_ZUTATEN_SUCHEN_ZIGEUNER_INFOZEILE 0x421d /* "Zutaten suchen" */
#define TXT_MN_ZUTATEN_SUCHEN_ZIGEUNER_UEBERSCHRIFT                            \
  0x421e /* "$Z$[Zutaten suchen$]" */
#define TXT_MN_ZUTATEN_SUCHEN_ZIGEUNER_SUCHEN 0x421f /* "1 %s sucht %s" */
#define TXT_MN_ZUTATEN_SUCHEN_ZIGEUNER_EVENT_GEFUNDEN                          \
  0x4222 /* "$A%s$N$BEiner %E %2S ist in %E %4G zurückgekehrt. Im Beut..." */
#define TXT_MN_ZUTATEN_SUCHEN_ZIGEUNER_EVENT_GEFUNDEN_KEIN_PLATZ               \
  0x4225 /* "$A%s$N$BEiner %E %2S ist in %E %4G zurückgekehrt.$NAber l..." */
#define TXT_MN_PLAUSCH_HALTEN_INFOZEILE 0x4226 /* "Pläuschchen halten" */
#define TXT_MN_PLAUSCH_HALTEN_UEBERSCHRIFT                                     \
  0x4227 /* "$Z$[Pläuschchen halten$]" */
#define TXT_MN_PLAUSCH_HALTEN_BEREITS_ANGEWENDET                               \
  0x4228 /* "$BIhr habt in dieser Runde bereits ein Pläuschchen gehalt..." */
#define TXT_MN_PLAUSCH_HALTEN_2D_AUSWAHL                                       \
  0x422a /* "$ZMit wem wollt Ihr Euch unterhalten?" */
#define TXT_MN_PLAUSCH_HALTEN_ACTION                                           \
  0x422b /* "$Z$[Pläuschchen halten$]$2A$B$8FF%1N3$9FF hält %i %s für ..." */
#define TXT_MN_PLAUSCH_HALTEN_BEWEISE 0x422c /* "Beweis" */
#define TXT_MN_PLAUSCH_HALTEN_CMD                                              \
  0x422d /* "Ja, ich hole schon mal den Wein!" */
#define TXT_MN_PLAUSCH_HALTEN_EVENT_SPIELER                                    \
  0x422f /* "$Z$[Ein Pläuschchen$]$2A$BMit durch den Wein gelockerter ..." */
#define TXT_MN_PLAUSCH_HALTEN_EVENT_OPFER                                      \
  0x4230 /* "$Z$[Ein Pläuschchen$]$2A$B$8FF%1N3$9FF hat Euch zu einem ..." */
#define TXT_HILFE_CONTACT_PRODUKTION_SCHNEIDER 0x4231 /* "Weben & Nähen" */
#define TXT_MN_KARTENSPIEL_INFOZEILE 0x4237           /* "Karten spielen" */
#define TXT_MN_KARTENSPIEL_INTRO 0x4238 /* "$Z$[Karten spielen$]" */
#define TXT_MN_KARTENSPIEL_INTRO_NO_OPPONENT                                   \
  0x4239 /* "%s$2A$ZMan hat momentan keine Lust, mit Euch zu spielen. ..." */
#define TXT_MN_KARTENSPIEL_GEWINNPLAN_CAPTION                                  \
  0x423e /* "$Z$[Wie kann ich die >Kaiserwahl< gewinnen?$]$N" */
#define TXT_MN_KARTENSPIEL_GEWINNPLAN_ENTRIES                                  \
  0x423f /* ">Ein Paar< = 2 gleiche Karten beliebiger Farbenkombination" */
#define TXT_MN_KARTENSPIEL_GEWINNPLAN_GEWICHTUNG                               \
  0x4247 /* "$Y$ZGewichtung der Kartenfarben$AHerz - Schell - Blatt - ..." */
#define TXT_MN_KARTENSPIEL_GEWINNPLAN_KEIN_ENTRY                               \
  0x4248 /* "$ZHat keiner der Spieler eine der folgenden Gewinn~kombin..." */
#define TXT_MN_KARTENSPIEL_GEWINNPLAN_BUTTON 0x4249 /* "Schließen" */
#define TXT_MN_KARTENSPIEL_PARTIE_BUTTONS 0x424a    /* "Setzen" */
#define TXT_MN_KARTENSPIEL_PARTIE_BEGINN_GEBER                                 \
  0x424f /* "$C$L%s %s ist Geber und bestimmt den Einsatz für diese Pa..." */
#define TXT_MN_KARTENSPIEL_PARTIE_BEGINN                                       \
  0x4251 /* "$LDie Kaiserwahl beginnt.$NDer Grundeinsatz beträgt %T." */
#define TXT_MN_KARTENSPIEL_PARTIE_POT 0x4252 /* "$C$LTopf: %T$2A" */
#define TXT_MN_KARTENSPIEL_PARTIE_KARTEN                                       \
  0x4253 /* "Vor Euch liegen nun 2 verdeckte und %s auf dem Tisch.$N" */
#define TXT_MN_KARTENSPIEL_PARTIE_EINSATZ_GEBER                                \
  0x4259 /* "Gebt den Einsatz für diese Runde vor." */
#define TXT_MN_KARTENSPIEL_PARTIE_EINSATZ                                      \
  0x425a /* "Der Einsatz für diese Runde beträgt %T.$NWas wollt Ihr tun?" */
#define TXT_MN_KARTENSPIEL_PARTIE_TAUSCHEN                                     \
  0x425b /* "Ihr könnt nun eine Eurer verdeckten Karten tauschen." */
#define TXT_MN_KARTENSPIEL_PARTIE_LETZTE_RUNDE                                 \
  0x425c /* "%s %s tauscht eine Karte aus.$N" */
#define TXT_MN_KARTENSPIEL_PARTIE_PASSEN_SPIELER                               \
  0x4263 /* "$N$ZWollt Ihr wirklich aufgeben?$2A%ia[Ja, meine Karten s..." */
#define TXT_MN_KARTENSPIEL_PARTIE_GEWONNEN                                     \
  0x4264 /* "$C%s %s gewinnt die Kaiserwahl mit %s und erhält den Topf..." */
#define TXT_MN_KARTENSPIEL_PARTIE_GEWONNEN_MIT 0x4266 /* "der höchsten Karte" */
#define TXT_LOBBY_CITY_INFO 0x4283                    /* "Stadt" */
#define TXT_LOBBY_PLAYER_INFO                                                  \
  0x4286 /* "Vorname"; +2: the label of the lobby info window's profession line; +3: the label of the lobby info window's faith line */
#define TXT_LOBBY_BUTTONS                                                      \
  0x428a /* "Bereit"; the label of the lobby's ready button (lobby_AddButtons, sv_ButtonRow); +1: the label of the lobby's character button (the player / profession pickers); +2: the label of the lobby's leave button */
#define TXT_LOBBY_READY                                                        \
  0x428d /* "** Bereit **"; the ready marker lobby_ShowPlayers appends to a ready player's line */
#define TXT_LOBBY_MSG_PRIVATE                                                  \
  0x428e /* "Privat"; the mark lobby_ShowChat puts after the sender's name of a private chat line */
#define TXT_NEW_TITEL_HERZOG                                                   \
  0x429f /* "$Y$RDer Kaiserlicher Palast, im %D$N$BAuf Grund Eures übe..." */
#define TXT_NEW_TITEL_HERZOG_FB                                                \
  0x42a0 /* "$A$Z$[Ein Titel wurde vergeben!$]$NDer Kaiser hat einen E..." */
#define TXT_NEW_TITEL_FUERST                                                   \
  0x42a1 /* "$Y$RDer Kaiserlicher Palast, im %D$N$BDurch Euren rühmlic..." */
#define TXT_NEW_TITEL_FUERST_FB                                                \
  0x42a2 /* "$A$Z$[Ein Titel wurde vergeben!$]$NDer Kaiser hat einen E..." */
#define TXT_NEW_TITEL_REICHSFUERST                                             \
  0x42a3 /* "$Y$RDer Kaiserlicher Palast, im %D$N$BUnserem Reich bedar..." */
#define TXT_NEW_TITEL_REICHSFUERST_FB                                          \
  0x42a4 /* "$A$Z$[Ein Titel wurde vergeben!$]$NDer Kaiser hat einen E..." */
#define TXT_NEW_AMT_REICHSKANZLER                                              \
  0x42ab /* "$Y$RKaiserlicher Palast, im %D$N$B%s, hiermit berufen Wir..." */
#define TXT_NEW_AMT_REICHSMARSCHALL                                            \
  0x42ad /* "$Y$RKaiserlicher Palast, im %D$N$B%s, hiermit berufen Wir..." */
#define TXT_NEW_AMT_GRAUE_EMINENZ                                              \
  0x42af /* "$Y$RVatikan, im %D$N$B%s, Wir, als oberster Hirte der ges..." */
#define TXT_NEW_AMT_ANNOUNCE                                                   \
  0x42b1 /* "$A$Z$[Ihr wurdet vorgeschlagen!$]$N$BIhr wurdet in die en..." */
#define TXT_NEW_KAISER_TOD                                                     \
  0x42b2 /* "$A$Z$[Eine Kunde vom kaiserlichen Hofe$]$2A$B$8FF%1N3$9FF..." */
#define TXT_NEW_KAISER_NEU                                                     \
  0x42b3 /* "$A$Z$[Eine Kunde vom kaiserlichen Hofe$]$2A$BDie Krönung ..." */
#define TXT_NEW_PAPST_TOD                                                      \
  0x42b4 /* "$A$Z$[Eine Kunde aus dem Vatikan$]$2A$B$8FF%1N3$9FF hat h..." */
#define TXT_NEW_PAPST_NEU                                                      \
  0x42b5 /* "$A$Z$[Eine Kunde aus dem Vatikan$]$2A$BHeuer wurde der ne..." */
#define TXT_MN_NEU_SPIONAGE_MENUE                                              \
  0x42b8 /* "$Z$[Spionage$]$N$BGebt an, wie der Spion bei der Überwach..." */
#define TXT_MN_NEU_SPIONAGE_CMD 0x42b9     /* "Ja, so sei es!" */
#define TXT_MN_NEU_SPIONAGE_QUALITY 0x42bb /* "schlampig" */
#define TXT_MN_NEU_SPIONAGE_FEEDBACK                                           \
  0x42bf /* "$N$Z$8FF%1N3$9FF wird die nächste Zeit überwacht..." */
#define TXT_MEISTERBRIEF_SELLNIVEAU                                            \
  0x42c2 /* "Minimales Verkaufspreisniveau:" */
#define TXT_UEBERSCHULDET                                                      \
  0x42c3 /* "$2A$[Schuldturm$]$NEure Gläubiger werden unruhig!$AEs kom..." */
#define TXT_BEFOERDERN_NICHT_IM_GEBAEUDE                                       \
  0x42c4 /* "$2AZum Befördern muss sich %1N3 im Gebäude befinden!" */
#define TXT_OPPONENTS_TITLE 0x42c5   /* "$Z$[Eure Gegner$]" */
#define TXT_OPPONENTS_SLIDER 0x42c6  /* "Gegner" */
#define TXT_OPPONENTS_BUTTONS 0x42cc /* "Weiter" */
#define TXT_SELBSTMORD_HEAD 0x42cf   /* "$Z$[Aus dem Fenster stürzen$]" */
#define TXT_SELBSTMORD_MENUE                                                   \
  0x42d1 /* "$BWollt Ihr aus dem Fenster springen und vorzeitig mit ei..." */
#define TXT_SELBSTMORD_FEEDBACK                                                \
  0x42d2 /* "Leider habt Ihr keine Nachkommen. Daher müßt Ihr wohl ode..." */
#define TXT_HILFE_CONTACT_SELBSTMORD 0x42d4 /* "Aus dem Fenster stürzen" */
#define TXT_GROSSBRAND                                                         \
  0x42d6 /* "$A$Z$[Feuer!$]$2A%E %G ist vom Brand erfaßt. Die Flammen ..." */
#define TXT_ROUTING_TITLE 0x42d9              /* "Handelsrouten" */
#define TXT_ROUTING_BUTTONS_EDIT 0x42dc       /* "Punkt bearbeiten" */
#define TXT_ROUTING_BUTTONS_INSERT 0x42dd     /* "Punkt hinzufügen" */
#define TXT_ROUTING_BUTTONS_SETTINGS 0x42de   /* "Weitere Optionen" */
#define TXT_ROUTING_BUTTONS_CONTINUE 0x42df   /* "Weiter" */
#define TXT_ROUTING_BUTTONS_KILL_POINT 0x42e1 /* "Punkt löschen" */
#define TXT_ROUTING_SETTINGS 0x42e2           /* "$Z$[Weitere Optionen$]" */
#define TXT_ROUTING_SETTINGS_KILL_ROUT 0x42e3 /* "Route löschen" */
#define TXT_ROUTING_SETTINGS_INTERVALL_PHASE 0x42e5 /* "sehr selten" */
#define TXT_ROUTING_SETTINGS_ACTIVE 0x42ea          /* "aus" */
#define TXT_ROUTING_SETTINGS_ACTIVE_BUTTONS 0x42ee  /* "Aktivieren" */
#define TXT_ROUTE_CITY_NO_MONEY                                                \
  0x42f0 /* "$Z$Y$[Import aus %s$]$N$BEiner Eurer %S konnte in %s kein..." */
#define TXT_X_CHOOSE_GRAVE 0x42f1 /* "Grab wählen" */
#define TXT_NEV_EMPLOYEE_DIES                                                  \
  0x42f4 /* "$N$Z$[Ein Angestellter stirbt!$]$N%1N4 aus %E %3G ist heu..." */
#define TXT_WERBUNG_SPIELER_GEFAENGNIS                                         \
  0x42f6 /* "$Z$[Eure Ehewerbung$]$2A$BDa Ihr die nächste Zeit in dies..." */
#define TXT_WERBUNG_PARTNER_GEFAENGNIS                                         \
  0x42f7 /* "$Z$[Eure Ehewerbung$]$2A$B$8FF%1N3$9FF scheint spurlos ve..." */
#define TXT_GRAVEYARD_ALREADY_OWN_GRAVE                                        \
  0x42f8 /* "$BIhr habt bereits in einem anderen Friedhof ein Familien..." */
#define TXT_DOMIZIL_PRAEMIE_ZAHLEN 0x42f9 /* "Prämie zahlen" */
#define TXT_SEL_ARBEITER 0x42fc           /* "Arbeiter" */
#define TXT_SCREENSHOT 0x42fd             /* "Screenshot gespeichert..." */

#endif
