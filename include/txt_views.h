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
   after: TXT_GEB_KEIN_GEBAEUDE_POOL). Only the groups the code reads by a fixed index are listed. */
#ifndef TXT_VIEWS_H
#define TXT_VIEWS_H

extern char *txt_Ptrs[0x4800]; /* 0x143a1c0, each text in its file's buffer */

#define TXT_TECHTREE_FEEDBACK                                                  \
  0x1e /* "In dieser Ausbaustufe ist kein Upgrade möglich!" */
#define TXT_BESTIMMTER_ARTIKEL 0x38                /* "der" */
#define TXT_UNBESTIMMTER_ARTIKEL 0x3b              /* "ein" */
#define TXT_POSSESIVPRONOMEN_2TER_FALL_PLURAL 0x3e /* "euer" */
#define TXT_JAHRESZEITEN 0x4c                      /* "Frühling" */
#define TXT_LADETEXT 0x6b                          /* "Bitte warten!" */
#define TXT_FEEDBACK_NETWORK_WAIT                                              \
  0x7a                       /* "$2A$ZWarte auf andere Mitspieler..." */
#define TXT_RUNDEN_ENDE 0x81 /* "$2AEs ist Zeit nach Hause zu gehen..." */
#define TXT_CURSORTEXT                                                         \
  0x83 /* "betreten"; what sv_DrawGateName appends to a gate's item name (a guess from the use); +1: what sv_DrawGateName appends to a room / building kind name (a guess from the use) */
#define TXT_NET_GAME_SPEED                                                     \
  0x86 /* "Nur der Server kann die Spielgeschwindigkeit ändern."; the status text ai_SpeedKeys shows to a network client that presses a speed key (only the host sets the speed); its wording is unknown */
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
#define TXT_M_VERSCHIEDENE_BETRIEB 0x9b /* "$Z$[Wählt einen Betrieb aus!$]" */
#define TXT_M_VERSCHIEDENE_OPFER 0x9c   /* "$Z$[Wählt Euer Opfer aus!$]" */
#define TXT_M_HANDEL_PRODUKTION_KEIN_SLOT_FREI                                 \
  0xbe /* "$N$ZIm Rohstofflager ist kein Slot mehr frei!" */
#define TXT_M_HANDEL_PRODUKTION_ROHSTOFF_FEHLT                                 \
  0xc0 /* "$N$ZDazu fehlen Euch die nötigen Rohstoffe!" */
#define TXT_M_HANDEL_TRANSPORT_OPTIONEN 0xd1 /* "Kaufen" */
#define TXT_M_HANDEL_TRANSPORT_MEISTER_KARREN                                  \
  0xf0 /* "Dieser Karren wird von einem Meister benutzt!" */
#define TXT_M_HANDEL_TRANSPORT_MARKTSTAND 0xf2 /* "Rohstoffe" */
#define TXT_M_HANDEL_TRANSPORT_MB_WEGWERFEN                                    \
  0xf9 /* "$Y$Z$[Waren wegwerfen$]$NWollt Ihr die Waren wirklich weg..." */
#define TXT_M_HANDEL_LAGEROPTIONEN_OPTIONEN 0xfb /* "Lagerplatz bauen" */
#define TXT_TITEL_MAENNLICH 0x114                /* ">Unfreier<" */
#define TXT_TITEL_WEIBLICH                                                     \
  0x11e /* ">Unfreie<"; +1: the honour title a female player's name line shows (the male one is TXT_TITEL_MAENNLICH + 1) */
#define TXT_BERUFE_MAENNLICH 0x130 /* "Kein Meistergrad" */
#define TXT_BERUFE_WEIBLICH                                                    \
  0x18f /* "Kein Meistergrad"; the female professions (the same job index as TXT_BERUFE_MAENNLICH) */
#define TXT_BERUFE_KLASSENNAME                                                 \
  0x1ee /* ""; the profession names the profession chooser shows, by kind */
#define TXT_PERSONAL_MAENNLICH 0x20d     /* "(Kein Personal - männlich)" */
#define TXT_PERSONAL_WEIBLICH 0x230      /* "(Kein Personal - weiblich)" */
#define TXT_AEMTER_MAENNLICH 0x253       /* "(Ohne Amt)" */
#define TXT_AEMTER_WEIBLICH 0x27b        /* "(Ohne Amt)" */
#define TXT_MAENNERNAMEN_DEUTSCH 0x2a7   /* "Adalger" */
#define TXT_FRAUENNAMEN_DEUTSCH 0x36c    /* "Agnes" */
#define TXT_NACHNAMEN_DEUTSCH 0x3ee      /* "Adaller" */
#define TXT_RELIGION 0x486               /* "katholisch" */
#define TXT_GESCHLECHT 0x489             /* "männlich" */
#define TXT_NIEMAND 0x48d                /* "Niemand" */
#define TXT_GEB_KEIN_GEBAEUDE_NAME 0x48e /* "Kein Gebäude" */
#define TXT_GEB_KEIN_GEBAEUDE_POOL 0x490 /* "" */
#define TXT_GEB_KLASSEN 0x95e            /* "Andere Gebäude (NULLOBJEKT)" */
#define TXT_OBJ_KEIN_OBJEKT_NAME 0x9a8   /* "NULL - Kein Objekt" */
#define TXT_OBJ_PERSONALBUCH_NAME 0xa0c  /* "Per~so~nal~buch" */
#define TXT_OBJ_INFORMATIONSPERGAMENT_NAME                                     \
  0xa5e /* "Infor~ma~tions~per~ga~ment"; the hover text of the contact_INFORMATION plate and of ob_INFORMATIONSPERGAMENT (both open ai_SpyReportsWindow) */
#define TXT_OBJ_MEISTERBRIEF_NAME 0xa82      /* "Meister~brief" */
#define TXT_OBJ_TEICH_NAME 0xb64             /* "Teich" */
#define TXT_OBJ_FLIEGENGLAS_NAME 0xb66       /* "Fliegen~glas" */
#define TXT_OBJ_TERRARIUM_NAME 0xb6e         /* "Ter~rarium" */
#define TXT_OBJ_TYPEN 0xf60                  /* "Allgemein" */
#define TXT_OBJ_AUSWIRKUNGEN_NULL_NAME 0xf98 /* "Keine Auswirkung - NULL" */
#define TXT_OBJ_SUB_KANN_NICHT_BENUTZT_WERDEN                                  \
  0xfe7 /* "$ZDieses Objekt kann nicht benutzt werden!" */
#define TXT_K_ALLGEMEIN_PAUSE 0x112d                  /* "Kampf pausiert..." */
#define TXT_K_WEITERE_MELDUNGEN_KEINE_MUNITION 0x11b9 /* "Keine Munition!" */
#define TXT_K_WEITERE_MELDUNGEN_KEINE_BOMBEN 0x11ba   /* "Keine Bomben mehr!" */
#define TXT_K_WEITERE_MELDUNGEN_KEINE_GRANATEN                                 \
  0x11bb                                         /* "Keine Granaten mehr!" */
#define TXT_K_WEITERE_MELDUNGEN_NOT_VALID 0x11bc /* "Nicht begehbar..." */
#define TXT_K_WEITERE_MELDUNGEN_AUFGEBEN 0x11bd  /* "Aufgeben" */
#define TXT_CUTSCENES_MB_PACHT_JA_NEIN                                         \
  0x11bf /* "%ia[Ja, ich nehme teil!]$A%in[Nein.]" */
#define TXT_CUTSCENES_MB_PACHT_JA 0x11c0 /* "%ia[Ja, ich nehme teil!]$A" */
#define TXT_CUTSCENES_MB_GEBURT_DORTHIN                                        \
  0x11c2 /* "$B$2A%ia[Oh, welch' Freude!]$N" */
#define TXT_CUTSCENES_MB_HINRICHTUNG_DORTHIN                                   \
  0x11c9 /* "$B$2A%ia[Weiter!!!]$N" */
#define TXT_CUTSCENES_MB_DUELL_DORTHIN                                         \
  0x11cd /* "%ia[Ich mache kurzen Prozeß!]" */
#define TXT_CUTSCENES_MB_DUELL_SCHON_TOT                                       \
  0x11ce /* "$A$Z$[Das Duell findet nicht statt!$]$NDa einer der Duell..." */
#define TXT_CUTSCENES_MB_DUELL_VERHINDERT                                      \
  0x11cf /* "$A$Z$[Das Duell findet nicht statt!$]$NDa einer der Duell..." */
#define TXT_CUTSCENES_MB_KAMPF_TRANSPORT_DORTHIN                               \
  0x11e2 /* "$2A%ia[Ja, auf in den Kampf!]$N" */
#define TXT_CUTSCENES_MB_KAMPF_GEBAEUDE_DORTHIN                                \
  0x11e5 /* "$2A%ia[Ja, metzeln...]$N" */
#define TXT_CUTSCENES_MB_KAMPF_PATROL_DORTHIN                                  \
  0x11e8 /* "$2A%ia[Ja, zückt die Schwerter!]$N" */
#define TXT_KAMMER_NAME_NOMINATIV 0x12b2  /* "Dynastien" */
#define TXT_TAGESORDNUNG_TITEL 0x139c     /* "$Z$[Tagesordnung einsehen$]" */
#define TXT_STADTGESETZE_INFOZEILE 0x13f3 /* "Verfassungs-Gesetze" */
#define TXT_STADTGESETZE_RECHTSPRECHUNG_HAERTE_NAME                            \
  0x13fd                              /* "Härte der Rechtsprechung" */
#define TXT_ZM_PREIS_INFOZEILE 0x1641 /* "Warenpreise manipulieren!" */
#define TXT_ZM_PREIS_MENUE                                                     \
  0x1644 /* "$BAls %s könnt Ihr für %a die Preise von 2 zufälligen %sP..."; +1: the raise button of ai_GuildLevel1Window; +2: the lower button of ai_GuildLevel1Window; +3: the close button of ai_GuildLevel1Window */
#define TXT_ZM_AUFWIEGELN_INFOZEILE 0x165d /* "Arbeiter aufwiegeln!" */
#define TXT_ZM_AUFWIEGELN_UEBERSCHRIFT                                         \
  0x165f /* "$Z$[Arbeiter aufwiegeln!$]"; the map-pick prompt of ai_GuildGiftEntry and the head of its callback's window */
#define TXT_ZM_POLITIK_SCHMIED_UND_TISCHLER_UEBERSCHRIFT                       \
  0x166c /* "$Z$[Zwist in einer Kammer sähen!$]"; the column menu prompt of ai_GuildLevel3Entry for the second offices 0x1f / 0x21 */
#define TXT_ZM_POLITIK_STEINMETZ_UEBERSCHRIFT                                  \
  0x1676 /* "$Z$[Bewunderung erzeugen!$]"; the column menu prompt of ai_GuildLevel3Entry for the second office 0x20 */
#define TXT_ZM_POLITIK_PARFUMEUR_UEBERSCHRIFT                                  \
  0x167e /* "$Z$[Jemanden aus dem Amt >entfernen<!$]"; the character pick prompt of ai_GuildLevel3Entry for the second office 0x1e */
#define TXT_ZM_ALREADY_USED                                                    \
  0x1686 /* "Ihr habt diese Massnahme in diesem Jahr bereits benutzt..."; the town hall's guild power is used already (amt_CanUseMayorPower2 returns -1) */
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
#define TXT_MN_TALENT_INFOZEILE 0x16ae      /* "Talent verbessern" */
#define TXT_MN_SPIONAGE_INFOZEILE 0x16f8    /* "Spionage" */
#define TXT_MN_SABOTAGE_INFOZEILE 0x16fe    /* "Sabotage" */
#define TXT_MN_VERPRUEGELN_INFOZEILE 0x1706 /* "Jemanden verprügeln lassen" */
#define TXT_MN_BEWEISE_SICHTEN_INFOZEILE 0x173e /* "Beweise sichten" */
#define TXT_MN_BESTECHEN_INFOZEILE 0x174b       /* "Bestechen" */
#define TXT_MN_DROHBRIEF_INFOZEILE 0x1757       /* "Drohbrief verfassen" */
#define TXT_MN_DROHBRIEF_2D_AUSWAHL 0x1758      /* "$ZWem wollt Ihr drohen?" */
#define TXT_MN_ANSCHWAERZEN_INFOZEILE 0x175e    /* "Jemanden anschwärzen" */
#define TXT_MN_FEST_INFOZEILE 0x1766            /* "Ein Fest geben" */
#define TXT_MN_GEBAEUDE_VERKAUFEN                                              \
  0x17c5 /* "$BWieviel wollt Ihr für %E %4G beim Rathaus veranschlagen..." */
#define TXT_MN_GEBAEUDE_RENOVIEREN_NICHT_MOEGLICH                              \
  0x17ca /* "$NEure Gebäude ist bereits$Ain tadellosem Zustand.$AEine ..." */
#define TXT_MN_GEBAEUDE_RAEUME_ERWEITERN 0x17ce /* "$C$Z$[Raum einrichten$]" */
#define TXT_MN_GEBAEUDE_KAUFEN                                                 \
  0x17db /* "$Z$[Gebäude kaufen$]$N$BWollt Ihr wirklich $8FF%2N3$9FF %..." */
#define TXT_MN_GEBAEUDE_KAUFANGEBOT                                            \
  0x17de /* "$BWieviel wollt Ihr $8FF%2N3$9FF für %b %4G bieten?$NAnge..." */
#define TXT_MN_GEBAEUDE_BAUEN_UEBERSCHRIFT                                     \
  0x17eb /* "$Z$[Gebäude bauen$]$N$L" */
#define TXT_MN_GEBAEUDE_BAUEN_FEEDBACK                                         \
  0x17f0 /* "Für diese Art von Gebäude steht leider kein Bauplatz zur ..." */
#define TXT_MN_GEBAEUDE_EVENT_BRAND                                            \
  0x17f7 /* "$A$[Gott sei Dank$]$NEure Löschversuche haben Erfolg geze..." */
#define TXT_MN_KRAEUTER_INFOZEILE 0x17fd /* "Ingredenzien suchen" */
#define TXT_MN_KRAEUTER_KEIN_ARBEITER                                          \
  0x1801 /* "$2AIhr müßt zuerst einen Arbeiter auswählen..." */
#define TXT_WS_INFOZEILE                                                       \
  0x1873 /* "Eine Partie >17< spielen"; the hover text of the contact_WUERFELSPIEL plate (the tavern listener 0x599af0) */
#define TXT_MN_STAMMTISCH_INFOZEILE                                            \
  0x188b /* "Stammtisch"; the hover text of the contact_STAMMTISCH plate (0x599af0) */
#define TXT_MN_DUNKLEECKE_INFOZEILE                                            \
  0x18ab /* "Mit dem finst'ren Gesellen sprechen"; the hover text of the ob_DUNKLE_ECKE plate (0x599af0) */
#define TXT_MN_KREDITE_INFOZEILE 0x18c8       /* "Kredite" */
#define TXT_MN_KREDITE_NEHMER_OPTIONEN 0x18ce /* "Kredit nehmen" */
#define TXT_MN_KREDITE_NEHMER_NEHMEN_RUECKMELDUNG                              \
  0x18d4 /* "$2A$ZIhr nehmt den Kredit..." */
#define TXT_MN_KREDITE_GEBER_OPTIONEN 0x18db /* "Personen" */
#define TXT_MN_GELDWECHSEL_INFOZEILE 0x18f4  /* "Geldwechsel" */
#define TXT_MN_GELDWECHSEL_NEHMER_INFOZEILE_START                              \
  0x18f7 /* "Welche Währung wollt Ihr tauschen?" */
#define TXT_MN_GELDWECHSEL_NEHMER_INFOZEILE_ERGEBNIS                           \
  0x18fc /* "Wählt eine andere Währung!" */
#define TXT_MN_GELDWECHSEL_GEBER_OPTIONEN 0x1906 /* "Gebühren ändern" */
#define TXT_MN_PAMPHLET_INFOZEILE                                              \
  0x190c /* "Jemanden per Pamphlet verunglimpfen" */
#define TXT_MN_ABLASSKAUF_INFOZEILE 0x195f       /* "Einen Ablaß kaufen" */
#define TXT_MN_TOP5_INFOZEILE 0x196a             /* "TOP-5 einsehen" */
#define TXT_MN_BESITZERTAUFE_INFOZEILE 0x1975    /* "Euren Glauben wechseln" */
#define TXT_MN_BEICHTE_INFOZEILE 0x197e          /* "Beichten" */
#define TXT_MN_BEICHTE_MENU 0x197f               /* "$Z$[Beichten$]$N" */
#define TXT_MN_SPENDENKAESTCHEN_INFOZEILE 0x1985 /* "Etwas spenden" */
#define TXT_MN_GOTTESDIENST_INIT_INFOZEILE                                     \
  0x198d                                   /* "Den Gottesdienst vorbereiten" */
#define TXT_MN_KERKERPLAN_INFOZEILE 0x19ac /* "Kerkerplan einsehen" */
#define TXT_MN_KERKER_BESTECHEN_INFOZEILE                                      \
  0x19b0 /* "Kerkermeister bestechen"; the plate text of the bribe contact contact_BESTECHEN (ai_DungeonBribeListener) */
#define TXT_MN_KERKER_BESTECHEN_KEIN_MEISTER                                   \
  0x19b5 /* "$Y$Z$[Pech gehabt$]$NLeider ist das Amt des Kerkermeister..." */
#define TXT_MN_DIEBESGILDE_ENTFUEHRUNG_INFOZEILE                               \
  0x19b7 /* "Jemanden entführen"; the hover text of the contact_ENTFUEHREN plate (ai_KidnapContact -> ai_KidnapStart) */
#define TXT_MN_DIEBESGILDE_ENTFUEHRUNG_GEHT_NICHT                              \
  0x19ba /* "$2A$B$8FF%4N3$9FF sitzt bereits im Gefängnis!"; +1: the message ai_KidnapStart shows when the building already has a kidnap event */
#define TXT_MN_DIEBESGILDE_LOESEGELD_INFOZEILE                                 \
  0x19c3 /* "Lösegeld fordern"; the hover text of the contact_LOESEGELD plate (ai_KidnapContact -> ai_RansomWindow) */
#define TXT_MN_DIEBESGILDE_LOESEGELD_FEEDBACK                                  \
  0x19c8 /* "$2AIhr habt zur Zeit keinen Gefangenen..." */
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
#define TXT_MN_DIEBESGILDE_EINBRUCH_NIEMAND_SELEKTIERT                         \
  0x19e3 /* "$ZHierfür müßt Ihr mindestens einen Dieb auswählen...$N" */
#define TXT_MN_DIEBESGILDE_EINBRUCH_NICHT_MOEGLICH                             \
  0x19e5 /* "$Z$[Einbruch nicht möglich$]$2A$BDazu benötigt Ihr eine b..." */
#define TXT_MN_DIEBESGILDE_EINBRUCH_NEW1                                       \
  0x19ec /* "Leider besitzt Ihr keinen Lagerraum und müßt einiges Dieb..." */
#define TXT_MN_DIEBESGILDE_ANGRIFF_STADTUEBERSICHT                             \
  0x19ed /* "$Z$[Gebäude angreifen!$]"; the prompt text the burglar-guild map picks (ai_OpenPickpocket, ai_AttackStart) pass to ai_MapPick */
#define TXT_MN_DIEBESGILDE_SPIONAGE_INFOZEILE                                  \
  0x19f5 /* "Gebäude ausspionieren"; the hover text of the contact_GEBAEUDE_AUSSPIONIEREN plate (ai_ThievesGuildListener -> ai_EspionageStart) */
#define TXT_MN_RATHAUS_BEWERBEN_MENUE                                          \
  0x1a01 /* "$ZAmtsbewerbung$N"; +1: ai_OfficeApplicationWindow's message when no office is open to the player; +2: ai_OfficeApplicationWindow's message when the player's AICHAR.level is below 2 (the slots 0x1a04 / 0x1a05 follow: 0x1a04 formats an office button); +5: ai_OfficeApplicationWindow's message when the offices open to the player all hold 4 applicants */
#define TXT_MN_RATHAUS_BEWERBEN_CMD0                                           \
  0x1a08 /* "Bewerben"; the apply button of ai_OfficeApplicantsWindow */
#define TXT_MN_RATHAUS_BEWERBEN_CMD1                                           \
  0x1a09 /* "Kammer"; the button of ai_OfficeApplicantsWindow that opens the office's column in the special-amount list */
#define TXT_MN_RATHAUS_BEWERBEN_CMD2                                           \
  0x1a0a /* "Info"; the button of ai_OfficeApplicantsWindow that opens the office's info (ai_AmountInfoWindow) */
#define TXT_MN_RATHAUS_BEWERBEN_FEEDBACK                                       \
  0x1a0d /* "$ZAmtsbewerbung$N$ZViel Glück."; ai_OfficeApplicationWindow's message after a successful application */
#define TXT_MN_RATHAUS_STADTKASSE_INFOZEILE 0x1a0e /* "Stadtkasse einsehen" */
#define TXT_MN_LAGERHAUS_STADTINFOS_INFOZEILE                                  \
  0x1a10 /* "Handelsinformationen"; the plate text of the map table ob_KARTENTISCH (ai_MapTableContact) */
#define TXT_MN_ZUNFTHAUS_GILDENKASSE_INFOZEILE 0x1a19 /* "Gildenkasse" */
#define TXT_MN_PERSONALBUCH_OPTIONEN_SUCHEN                                    \
  0x1a22 /* "%it[Für %T nach %u %3s suchen]" */
#define TXT_MN_PERSONALBUCH_STATISTIK 0x1a2a  /* "Lohnniveau" */
#define TXT_MN_PERSONALBUCH_BEHANDLUNG 0x1a2e /* "sehr lasch" */
#define TXT_MN_PERSONALBUCH_PRAEMIE_FEEDBACK                                   \
  0x1a35 /* "$2AEure Arbeiter freuen sich über die Prämie und werden E..." */
#define TXT_MN_PERSONALBUCH_ENTLASSEN                                          \
  0x1a36 /* "$AWollt Ihr den Arbeiter wirklich entlassen?$N%ia[Ja, das..." */
#define TXT_MN_PERSONALBUCH_TRANSPORTER 0x1a3d /* "Schnell dorthin" */
#define TXT_MN_PERSONALBUCH_NIEMAND 0x1a42     /* "Niemand" */
#define TXT_MN_TRAINIEREN_INFOZEILE_KAMPF                                      \
  0x1a43 /* ">Kampf< trainieren lassen"; the hover text of the ob_ZIELSCHEIBE plate (its click opens ai_TrainingWindow) */
#define TXT_MN_TRAINIEREN_INFOZEILE_NACHT                                      \
  0x1a44 /* ">Nacht und Nebel< trainieren lassen"; the hover text of the ob_STROHPUPPE and contact_NACHT plates (both open ai_TrainingWindow) */
#define TXT_MN_TRAINIEREN_NIEMAND_SELEKTIERT                                   \
  0x1a49 /* "$2AIhr müßt mindestens einen Eurer Untertanen anwählen!" */
#define TXT_MN_WEINKELLER_INFOZEILE 0x1a4b /* "Geheimversteck" */
#define TXT_MN_GELIEBTE_INFOZEILE 0x1a4e   /* "Eure >Bekanntschaften<" */
#define TXT_MN_GELIEBTE_VERFEINDEN 0x1a5a  /* "$Z$[Wählt ein Opfer$]" */
#define TXT_MN_GELIEBTE_BTN_CANCEL 0x1a5c  /* "Liaison beenden" */
#define TXT_MN_GELIEBTE_BTN_ACTION 0x1a5d  /* "Verfeinden" */
#define TXT_MN_STADTWACHE_NIEMAND_SELEKTIERT                                   \
  0x1a5e /* "$ZIhr müßt mindestens einen Söldner auswählen ...$N" */
#define TXT_MN_STADTWACHE_STREIFE_INFOZEILE                                    \
  0x1a67 /* "Streife"; the hover text of the contact_PATROL plate (ai_CityWatchListener); the wording is unknown */
#define TXT_MN_STADTWACHE_STREIFE_STADTUEBERSICHT                              \
  0x1a68 /* "$Z$[Wählt ein Gebäude aus!$]"; the prompt text of the city watch patrol map pick (ai_PatrolStart) */
#define TXT_MN_STADTWACHE_RAZZIA_STADTUEBERSICHT                               \
  0x1a6c /* "$Z$[Wählt ein Gebäude aus!$]"; the prompt text of the city watch raid map pick (ai_RaidStart) */
#define TXT_MN_STADTWACHE_UMLAND_INFOZEILE                                     \
  0x1a6e /* "$Im Umland patrouillieren"; the hover text of the ob_WACHPLAN plate (ai_CityWatchListener); the wording is unknown */
#define TXT_MN_STADTWACHE_UMLAND_STADTUEBERSICHT                               \
  0x1a6f /* "$Z$[Wählt eine Route aus!$]"; the prompt text of the city watch plan map pick (ai_WatchPlanStart) */
#define TXT_MN_STADTWACHE_BETRIEBSPRUEFUNG_INFOZEILE                           \
  0x1a71 /* "Einen Betrieb überprüfen"; the hover text of the ob_ZOLLKASSE and ob_ZOLLKASSE_MIT_GEHEIMFACH plates (ai_CityWatchListener); the wording is unknown */
#define TXT_MN_STADTWACHE_BETRIEBSPRUEFUNG_STADTUEBERSICHT                     \
  0x1a72 /* "$Z$[Wählt ein Gebäude aus!$]"; the prompt text of the city watch arrest map pick (ai_ArrestStart -> ai_ArrestWindow); the wording is unknown */
#define TXT_MN_STADTWACHE_BETRIEBSPRUEFUNG_NUR_EINER                           \
  0x1a74 /* "$2A$Z$[Betriebsprüfung$]$2ABetriebsprüfungen werden nur v..." */
#define TXT_MN_RAEUBER_NIEMAND_SELEKTIERT                                      \
  0x1a79 /* "$ZIhr müßt mindestens einen Räuber auswählen ...$N" */
#define TXT_MN_RAEUBER_RAUBZUG_INFOZEILE                                       \
  0x1a82 /* "Raubüberfall"; the hover text of the contact_RAUBUEBERFALL plate (its click opens ai_OpenRaid) */
#define TXT_MN_RAEUBER_SCHUTZGELD_STADTUEBERSICHT                              \
  0x1a8a /* "$Z$[Wählt ein Gebäude aus!$]"; the pick prompt ai_OpenBribe hands to ai_MapPick for the bribe */
#define TXT_MN_RAEUBER_TRANSPORTER_UEBERFALL_STADTUEBERSICHT                   \
  0x1a94 /* "$ZWelche Route wollt Ihr >belauern<?"; the pick prompt ai_BreakInWindow hands to ai_MapPick for the burglar-guild break-in */
#define TXT_CUT_TOD 0x1ab2 /* "$ZIhr seid tot, wählt einen Nachfolger!" */
#define TXT_M0_PERSOENLICH_GESCHLECHT                                          \
  0x1ad4                                 /* "$ZGebt nun Euer Geschlecht an!" */
#define TXT_M0_PERSOENLICH_GLAUBE 0x1ad7 /* "$ZWas ist Euer Glaube?$A" */
#define TXT_M0_PERSOENLICH_CHARAKTER_LISTE_BERUFSGRUPPEN                       \
  0x1af0 /* "Dieb"; the nine template model names main_ChooseFamily places (the family figure k) */
#define TXT_M0_PERSOENLICH_CHARAKTER_WARTEN                                    \
  0x1af9 /* "$2A$ZBitte warten...$AStammbaum wird erzeugt." */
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
#define TXT_OPTIONEN_NETZWERK_KEIN_SERVER                                      \
  0x1cab /* "$2AKonnte Server nicht starten!" */
#define TXT_OPTIONEN_NETZWERK_WARTEN 0x1cad /* "$CWarte auf andere Spieler$A" */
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
#define TXT_OPTIONEN_NETZWERK_BUTTON_CONNECT 0x1cbd /* "Verbinden" */
#define TXT_OPTIONEN_NETZWERK_BUTTON_REFRESH 0x1cbe /* "Aktualisieren" */
#define TXT_OPTIONEN_NETZWERK_BUTTON_DIRECT 0x1cbf  /* "Direkt verbinden" */
#define TXT_OPTIONEN_NETZWERK_CHAT_BUTTON 0x1cc2    /* "Senden" */
#define TXT_OPTIONEN_LOAD_GAME_FALSCHE_VERSION                                 \
  0x1cc4 /* "$2AFalsche Version eines Savegames!" */
#define TXT_OPTIONEN_LOAD_GAME_SLOT_INFO_LEER                                  \
  0x1cc7 /* "Stadt:$2T$ADatum:$2T$ASpielername:$2T$ABeruf:$2T" */
#define TXT_OPTIONEN_LOAD_GAME_SICHERHEITS_ABFRAGE                             \
  0x1cc9 /* "$2AWollt Ihr den Spielstand wirklich Laden?$N$2T%ia[Ja!]$..." */
#define TXT_OPTIONEN_SAVE_GAME_WARTEN                                          \
  0x1cca /* "$2ABitte warten... Spiel wird gespeichert!" */
#define TXT_OPTIONEN_SAVE_GAME_OVERWRITE                                       \
  0x1ccb /* "$2AWollt Ihr den bereits existierenden Spielstand übersch..." */
#define TXT_OPTIONEN_FILESELECTOR_NEW1 0x1ccd /* "NoName" */
#define TXT_OPTIONEN_MESSAGE_FILTER_BEZEICHNUNG                                \
  0x1cd0 /* "Gesetzesänderungen" */
#define TXT_PRV_IM_KERKER                                                      \
  0x1cdf /* "$2A$ZDa Ihr im Kerker zu Gast seid , könnt Ihr keines Eur..." */
#define TXT_BEREITS_GEBRAUCHT                                                  \
  0x1ce0 /* "Ihr habt von diesem Privileg bereits Gebrauch gemacht ..." */
#define TXT_PA_BERUF_WECHSELN_MENU_MEISTERGRAD                                 \
  0x1d39 /* "%i. Meistergrad~ %s" */
#define TXT_PA_ERPRESSUNG_EVENT_VERSUCH_UNMOEGLICH                             \
  0x1d50 /* "$ZLeider besitzt Ihr nicht genug Beweise für eine Erpressung" */
#define TXT_PA_EINFLUSS_ERZEUGEN_INFOZEILE_1                                   \
  0x1e08 /* "$ZBei wem wollt Ihr Euch einschmeicheln?" */
#define TXT_PA_AMTSRAUSWURF_INFOZEILE                                          \
  0x1e0e /* "$ZWelche Amtsperson wollt Ihr entlassen?" */
#define TXT_PA_STADTRAT_EINFLUSS_INFOZEILE                                     \
  0x1e16 /* "$ZWelche Amtsperson wollt Ihr anweisen?" */
#define TXT_PA_KIRCHE_EINFLUSS_INFOZEILE                                       \
  0x1e1d                      /* "$ZWelche Amtsperson wollt Ihr anweisen?" */
#define TXT_PANEL_GELD 0x1f00 /* "Ihr habt kein Geld" */
#define TXT_PANEL_ROLLOVER_INVENTAR 0x1f42    /* "Inventar öffnen" */
#define TXT_PANEL_ROLLOVER_FINANZEN 0x1f43    /* "Geld und Besitz" */
#define TXT_PANEL_ROLLOVER_PRIVILEGIEN 0x1f44 /* "Eure Privilegien" */
#define TXT_PANEL_ROLLOVER_STAMMBAUM 0x1f45   /* "Stammbaum" */
#define TXT_PANEL_ROLLOVER_KARTE 0x1f46       /* "Karte" */
#define TXT_PANEL_ROLLOVER_STADTWAPPEN 0x1f47 /* "Stadtinformationen" */
#define TXT_PANEL_ROLLOVER_PUNKTE 0x1f48      /* "Dynastienvergleich" */
#define TXT_SPIELERINFO_OPTIONSZEILE_LINKS_OBEN_1 0x1f54 /* "Alter: " */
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
#define TXT_OZ_UEBERSCHRIFT                                                    \
  0x2055 /* "$Z$[Geschlossen!$]"; the title of the message ai_MayEnterBuilding shows when a building is closed (its texts 0x2056 .. 0x2058 follow) */
#define TXT_HTK_NICHT_BELEGT 0x205d /* "Nicht belegt." */
#define TXT_HTK_LOESCHEN 0x206a     /* "Löschen" */
#define TXT_HTK_BELEGEN 0x206b      /* "Belegen" */
#define TXT_HINTS_D                                                            \
  0x209c /* "$Y$Z$[Gebäudezustand$]$NKontrolliert regelmäßig den Zusta..."; the 27 tip texts the tips event 0x84 shows (he.c 0x567c00; filled by txt_LoadTextFile) */
#define TXT_MESSAGES_PRANGER                                                   \
  0x20d0 /* "Eure Prangerstrafe..."; the AP event name the pillory-punishment event 0x5c registers */
#define TXT_MAILAND 0x37e5                        /* "00.00.1400" */
#define TXT_TUTORIAL_MAIN_MENU 0x3f19             /* "Tutorial" */
#define TXT_TUTORIAL_CHR_NAME 0x3f22              /* "Hans" */
#define TXT_GELDLEIHE_GELDWECHSEL_BESITZER 0x3fd6 /* "Zum Geldwechsel" */
#define TXT_ENTFUEHRUNG_AP 0x3fd8 /* "Vertuschung einer Entführung" */
#define TXT_BETRIEBS_PRUEFUNG_NICHT_MOEGELICH                                  \
  0x3fdc /* "$2A$Z$[Betriebsprüfung$]$2ADieses Gebäude wurde in diesem..." */
#define TXT_MEISTER_UEBERSICHT_BUTTONS 0x3fdd /* "Finanzen" */
#define TXT_MISC_STUFF_PIECES 0x3fe8          /* "Stk." */
#define TXT_NEW_FLUCHT_CONTACT                                                 \
  0x3fef /* "Ausbrechen"; the hover text of the contact_AUSBRECHEN plate (ai_KidnapContact -> ai_HostageEscape) */
#define TXT_ATTENTAETER_FEEDBACK_NEG                                           \
  0x3ff7 /* "$A$ZEuer Attentäter führt bereits einen Auftrag aus. Wart..." */
#define TXT_ATTENTAETER_FEEDBACK_BACK                                          \
  0x3ff9 /* "$Z$[Euer Attentäter kehrt zurück$]$2A$BEuer Attentäter is..." */
#define TXT_MN_VERGIFTEN_INFOZEILE 0x3ffa /* "Jemanden vergiften lassen" */
#define TXT_MN_VERGIFTEN_2D_AUSWAHL                                            \
  0x3ffc /* "$ZWen wollt Ihr vergiften lassen?" */
#define TXT_MN_VERGIFTEN_ACTION_CHOICE 0x3fff     /* "Schwere des Giftes:" */
#define TXT_MN_BEWEISE_FAELSCHEN_INFOZEILE 0x400b /* "Beweise fälschen" */
#define TXT_MN_BEWEISE_FAELSCHEN_2D_AUSWAHL                                    \
  0x400d /* "$ZGegen wen wollt Ihr Beweise fälschen?" */
#define TXT_MN_BEWEISE_FAELSCHEN_ACTION_CHOICE                                 \
  0x4010 /* "Schwere des Verbrechens:" */
#define TXT_MN_SPIONE_AUSSCHALTEN_INFOZEILE 0x401b /* "Spione ausschalten" */
#define TXT_MN_SPIONE_AUSSCHALTEN_ACTION_CHOICE                                \
  0x4020 /* "Überwachungsqualität:" */
#define TXT_MN_SCHLEICHENDE_LAEHMUNG_INFOZEILE                                 \
  0x402a /* "Schleichende Lähmung" */
#define TXT_MN_SCHLEICHENDE_LAEHMUNG_2D_AUSWAHL                                \
  0x402c /* "$ZWen wollt Ihr lähmen?" */
#define TXT_MN_ALCHIMISTENVERTRAG_INFOZEILE 0x4037 /* "Alchimistenvertrag" */
#define TXT_MN_ALCHIMISTENVERTRAG_UEBERSCHRIFT                                 \
  0x4039                                        /* "$Z$[Alchimistenvertrag$]" */
#define TXT_MN_ALCHIMISTENVERTRAG_EMPLOY 0x4042 /* "Einstellen" */
#define TXT_MN_ALCHIMISTENVERTRAG_MISC                                         \
  0x4048 /* "$N$ZIhr habt bereits einen Alchimisten unter Vertrag." */
#define TXT_MN_REZEPTBUCH_INFOZEILE 0x404e /* "Rezeptbuch" */
#define TXT_MN_REZEPTBUCH_CMD 0x4053       /* "Erfinden" */
#define TXT_MN_KANONE_INFO 0x405d          /* "Mit Kanone schießen" */
#define TXT_MN_KANONE_BALKEN 0x405e        /* "Windstärke" */
#define TXT_MN_KANONE_TYPES 0x4061         /* "Kaliber" */
#define TXT_MN_KANONE_CALIBER 0x4063       /* "15 Pfünder" */
#define TXT_MN_KANONE_COSTS 0x4068         /* "Beschußkosten:" */
#define TXT_FRIEDHOF_NIEMAND_SELEKTIERT                                        \
  0x4093 /* "$ZIhr müßt erst einen Gehilfen selektieren." */
#define TXT_MN_HEIMSUCHUNG_INFOZEILE 0x4094 /* "Jemanden erschrecken lassen" */
#define TXT_MN_HEIMSUCHUNG_2D_AUSWAHL                                          \
  0x4095 /* "$ZWen wollt Ihr heimsuchen lassen?" */
#define TXT_MN_HEIMSUCHUNG_FEEDBACK                                            \
  0x409a /* "$ADer Plagegeist  macht sich auf, Euren Auftrag zu erfüllen." */
#define TXT_MN_ALTERN_LASSEN_INFOZEILE 0x40a0 /* "Jemanden altern lassen" */
#define TXT_MN_ALTERN_LASSEN_2D_AUSWAHL                                        \
  0x40a1 /* "$ZWen wollt Ihr altern lassen?" */
#define TXT_MN_NEBEL_DES_GRAUENS_INFOZEILE                                     \
  0x40b4 /* "Nebel des Grauens losschicken" */
#define TXT_MN_NEBEL_DES_GRAUENS_UEBERSCHRIFT                                  \
  0x40b6 /* "$Z$[Nebel des Grauens$]" */
#define TXT_MN_NEBEL_DES_GRAUENS_CHOICE_RADIUSLABEL 0x40bf /* "Radius" */
#define TXT_MN_NEBEL_DES_GRAUENS_CHOICE_RADIUS 0x40c0      /* "Klein" */
#define TXT_MN_NEBEL_DES_GRAUENS_CHOICE_INTENSITAETLABEL                       \
  0x40c3                                                   /* "Intensität" */
#define TXT_MN_NEBEL_DES_GRAUENS_CHOICE_INTENSITAET 0x40c4 /* "Niedrig" */
#define TXT_MN_SEANCE_UEBERSCHRIFT 0x40cc                  /* "$Z$[Seance$]" */
#define TXT_MN_SEANCE_BEREITS_ANGEWENDET                                       \
  0x40cd /* "$BIhr habt in dieser Runde bereits einmal einen Geist um ..." */
#define TXT_MN_SEANCE_FEEDBACK                                                 \
  0x40d4 /* "$BLeider könnt Ihr erst wieder im %D eine Seance abhalten..." */
#define TXT_MN_VERSICHERUNG_INFOZEILE 0x40f4  /* "Pakt mit dem Tod" */
#define TXT_MN_LIEGEPLAN_INFOZEILE 0x4104     /* "Liegeplan" */
#define TXT_MN_LIEGEPLAN_BUTTONBAR 0x4117     /* "Grab mieten" */
#define TXT_MN_GRABPFLEGE_INFOZEILE 0x411d    /* "Grabpflege" */
#define TXT_MN_GRABPFLEGE_UEBERSCHRIFT 0x411e /* "$Z$[Grabpflege$]" */
#define TXT_MN_GRABPFLEGE_IN_PROGRESS                                          \
  0x411f /* "$ZDiese Grabstätte wird bereits gepflegt..." */
#define TXT_MN_ZUTATEN_SUCHEN_INFOZEILE 0x4127      /* "Knochen suchen" */
#define TXT_MN_GEHILFEN_ERSCHAFFEN_INFOZEILE 0x4130 /* "Gehilfen erschaffen" */
#define TXT_MN_GEHILFEN_ERSCHAFFEN_UEBERSCHRIFT                                \
  0x4131 /* "$Z$[Gehilfen erschaffen$]" */
#define TXT_MN_GEHILFEN_VERBESSERN_INFOZEILE 0x4137 /* "Gehilfen verbessern" */
#define TXT_MN_GEHILFENBUCH_PRAEMIE_FEEDBACK                                   \
  0x4142 /* "$2A$ZEure Gehilfen freuen sich über das Ungeziefer und we..." */
#define TXT_HILFE_CONTACT_PRODUKTION_FRIEDHOFSKAPELLE 0x4155 /* "Herstellung" */
#define TXT_HILFE_CONTACT_SEANCE 0x4169 /* "Mit Verstorbenen sprechen" */
#define TXT_AHM_ATTRIBNAME 0x4172       /* "Kreativität" */
#define TXT_AHM_VN_BEGIN 0x417a         /* "Arminius" */
#define TXT_AHM_NN_BEGIN 0x4193         /* "der Quacksalber" */
#define TXT_AHM_ACTION_NULL 0x41ac      /* "" */
#define TXT_AHM_REZEPTE_VOLL                                                   \
  0x41b0 /* "$ZDas >Wissen< Eures Alchimisten ist ausgeschöpft - er ka..." */
#define TXT_MN_BLUTRACHE_INFOZEILE 0x41b1    /* "Blutrache" */
#define TXT_MN_BLUTRACHE_UEBERSCHRIFT 0x41b2 /* "$Z$[Blutrache$]" */
#define TXT_MN_BLUTRACHE_BEREITS_ANGEWENDET                                    \
  0x41b3 /* "$BIhr habt in dieser Runde bereits einmal eine Blutrache ..." */
#define TXT_MN_BLUTRACHE_2D_AUSWAHL_OPFER                                      \
  0x41b4 /* "$ZAuf wen soll die Blutrache abzielen?" */
#define TXT_MN_BLUTRACHE_CMD 0x41b7 /* "Die Blutrache anzetteln" */
#define TXT_MN_BLUTRACHE_EVENT_OPFER                                           \
  0x41ba /* "$Z$[Eine Blutfehde$]$2A$BIhr werdet das Opfer einer schli..." */
#define TXT_MN_FLUCH_WIRKEN_INFOZEILE 0x41c0 /* "Jemanden verfluchen lassen" */
#define TXT_MN_FLUCH_WIRKEN_UEBERSCHRIFT                                       \
  0x41c1 /* "$Z$[Jemanden verfluchen lassen$]" */
#define TXT_MN_FLUCH_WIRKEN_BEREITS_ANGEWENDET                                 \
  0x41c2 /* "$BIhr habt in dieser Runde bereits jemanden verfluchen la..." */
#define TXT_MN_FLUCH_WIRKEN_2D_AUSWAHL                                         \
  0x41c3 /* "$ZWen wollt Ihr verfluchen lassen?" */
#define TXT_MN_FLUCH_WIRKEN_FLUECHE_SLIDER 0x41ca /* "Siechtum" */
#define TXT_MN_FLUCH_WIRKEN_CMD_FLUCH 0x41d8 /* "Ja, Pech und Verderben!" */
#define TXT_MN_BETTELN_INFOZEILE 0x41e5      /* "Betteln gehen" */
#define TXT_MN_BETTELN_CMD 0x41e8            /* "Ja, geht los" */
#define TXT_MN_BETTELN_NIEMAND_SELEKTIERT                                      \
  0x41ea /* "$ZZum Betteln müßt Ihr mindestens einen Gaukler auswählen..." */
#define TXT_MN_THEATERSTUECK_INFOZEILE 0x41f3   /* "Theaterstück vorbereiten" */
#define TXT_MN_THEATERSTUECK_CMD 0x41f6         /* "Ja, so soll es sein!" */
#define TXT_MN_EHRERBIETUNG_INFOZEILE 0x4206    /* "Ehrerbietung" */
#define TXT_MN_EHRERBIETUNG_UEBERSCHRIFT 0x4207 /* "$Z$[Ehrerbietung$]" */
#define TXT_MN_EHRERBIETUNG_BEREITS_ANGEWENDET                                 \
  0x4208 /* "$BIhr habt in dieser Runde bereits eine Ehrerbietung erwi..." */
#define TXT_MN_EHRERBIETUNG_2D_AUSWAHL                                         \
  0x4209 /* "$ZWem wollt Ihr eine Ehrerbietung erweisen?" */
#define TXT_MN_EHRERBIETUNG_CMD 0x420c /* "Ja, man soll mich lieben!" */
#define TXT_MN_ZUTATEN_SUCHEN_ZIGEUNER_INFOZEILE 0x421d /* "Zutaten suchen" */
#define TXT_MN_PLAUSCH_HALTEN_INFOZEILE 0x4226 /* "Pläuschchen halten" */
#define TXT_MN_PLAUSCH_HALTEN_BEREITS_ANGEWENDET                               \
  0x4228 /* "$BIhr habt in dieser Runde bereits ein Pläuschchen gehalt..." */
#define TXT_MN_PLAUSCH_HALTEN_2D_AUSWAHL                                       \
  0x422a /* "$ZMit wem wollt Ihr Euch unterhalten?" */
#define TXT_HILFE_CONTACT_PRODUKTION_SCHNEIDER 0x4231 /* "Weben & Nähen" */
#define TXT_MN_KARTENSPIEL_INFOZEILE 0x4237           /* "Karten spielen" */
#define TXT_MN_KARTENSPIEL_GEWINNPLAN_ENTRIES                                  \
  0x423f /* ">Ein Paar< = 2 gleiche Karten beliebiger Farbenkombination" */
#define TXT_MN_KARTENSPIEL_GEWINNPLAN_BUTTON 0x4249 /* "Schließen" */
#define TXT_MN_KARTENSPIEL_PARTIE_BUTTONS 0x424a    /* "Setzen" */
#define TXT_MN_KARTENSPIEL_PARTIE_BEGINN_GEBER                                 \
  0x424f /* "$C$L%s %s ist Geber und bestimmt den Einsatz für diese Pa..." */
#define TXT_MN_KARTENSPIEL_PARTIE_EINSATZ_GEBER                                \
  0x4259 /* "Gebt den Einsatz für diese Runde vor." */
#define TXT_MN_KARTENSPIEL_PARTIE_TAUSCHEN                                     \
  0x425b /* "Ihr könnt nun eine Eurer verdeckten Karten tauschen." */
#define TXT_MN_KARTENSPIEL_PARTIE_LETZTE_RUNDE                                 \
  0x425c                           /* "%s %s tauscht eine Karte aus.$N" */
#define TXT_LOBBY_CITY_INFO 0x4283 /* "Stadt" */
#define TXT_LOBBY_PLAYER_INFO                                                  \
  0x4286 /* "Vorname"; +2: the label of the lobby info window's profession line; +3: the label of the lobby info window's faith line */
#define TXT_LOBBY_BUTTONS                                                      \
  0x428a /* "Bereit"; the label of the lobby's ready button (lobby_AddButtons, sv_ButtonRow); +1: the label of the lobby's character button (the player / profession pickers); +2: the label of the lobby's leave button */
#define TXT_LOBBY_READY                                                        \
  0x428d /* "** Bereit **"; the ready marker lobby_ShowPlayers appends to a ready player's line */
#define TXT_LOBBY_MSG_PRIVATE                                                  \
  0x428e /* "Privat"; the mark lobby_ShowChat puts after the sender's name of a private chat line */
#define TXT_MN_NEU_SPIONAGE_CMD 0x42b9     /* "Ja, so sei es!" */
#define TXT_MN_NEU_SPIONAGE_QUALITY 0x42bb /* "schlampig" */
#define TXT_OPPONENTS_SLIDER 0x42c6        /* "Gegner" */
#define TXT_OPPONENTS_BUTTONS 0x42cc       /* "Weiter" */
#define TXT_SELBSTMORD_FEEDBACK                                                \
  0x42d2 /* "Leider habt Ihr keine Nachkommen. Daher müßt Ihr wohl ode..." */
#define TXT_HILFE_CONTACT_SELBSTMORD 0x42d4   /* "Aus dem Fenster stürzen" */
#define TXT_ROUTING_TITLE 0x42d9              /* "Handelsrouten" */
#define TXT_ROUTING_BUTTONS_EDIT 0x42dc       /* "Punkt bearbeiten" */
#define TXT_ROUTING_BUTTONS_INSERT 0x42dd     /* "Punkt hinzufügen" */
#define TXT_ROUTING_BUTTONS_SETTINGS 0x42de   /* "Weitere Optionen" */
#define TXT_ROUTING_BUTTONS_CONTINUE 0x42df   /* "Weiter" */
#define TXT_ROUTING_BUTTONS_KILL_POINT 0x42e1 /* "Punkt löschen" */
#define TXT_ROUTING_SETTINGS_KILL_ROUT 0x42e3 /* "Route löschen" */
#define TXT_ROUTING_SETTINGS_INTERVALL_PHASE 0x42e5 /* "sehr selten" */
#define TXT_ROUTING_SETTINGS_ACTIVE 0x42ea          /* "aus" */
#define TXT_ROUTING_SETTINGS_ACTIVE_BUTTONS 0x42ee  /* "Aktivieren" */
#define TXT_X_CHOOSE_GRAVE 0x42f1                   /* "Grab wählen" */
#define TXT_GRAVEYARD_ALREADY_OWN_GRAVE                                        \
  0x42f8 /* "$BIhr habt bereits in einem anderen Friedhof ein Familien..." */
#define TXT_DOMIZIL_PRAEMIE_ZAHLEN 0x42f9 /* "Prämie zahlen" */
#define TXT_SEL_ARBEITER 0x42fc           /* "Arbeiter" */
#define TXT_SCREENSHOT 0x42fd             /* "Screenshot gespeichert..." */

#endif
