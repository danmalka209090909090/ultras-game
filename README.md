# 🔥 Ultras – משחק אולטראס מציאותי (Unreal Engine 5)

## מה יש כבר
| קובץ | מה הוא עושה |
|---|---|
| `Source/UltrasGame/Public/UltrasTypes.h` | פרופיל שחקן (שם, גיל, מוצא, עיר, קבוצה, תפקיד), דרגות, נתוני קבוצה |
| `Source/UltrasGame/Public/UltrasGameInstance.h` | מוניטין ← דרגות, משטרה ← מעצר והרחקה, שמירה וטעינה |
| `Source/UltrasGame/Public/BarDialogueComponent.h` | הפגישה בבר: הראש שואל, והתשובות נכנסות לפרופיל (במקום שאלון) |
| `Content/Data/BarDialogue.json` | התסריט של הפגישה בבר, בעברית |
| `Content/Data/Teams.json` | 7 קבוצות: צבעים, אצטדיון, יריבות, קצב תוף (BPM) |
| `Config/DefaultEngine.ini` | גרפיקה מציאותית: Lumen, ray tracing, צללים וירטואליים |

> שמות הארגונים והברים בדויים בכוונה, כדי להימנע מבעיות זכויות ומתביעות.

## דרישות מחשב
- Windows 10/11, כרטיס מסך **RTX 2070 ומעלה** (מומלץ RTX 3060+), **32GB RAM**, ו-SSD עם 150GB פנויים
- **Epic Games Launcher** ובתוכו **Unreal Engine 5.5** (או גרסה חדשה יותר)
- **Visual Studio 2022** עם הרכיב "Game development with C++"

## התקנה – צעד אחר צעד
1. לחץ קליק ימני על `UltrasGame.uproject` ← **Generate Visual Studio project files**
2. לחץ פעמיים על `UltrasGame.uproject`. כשהוא שואל אם לבנות את הקוד, ענה **Yes**
3. **ייבוא הנתונים:** גרור את `Content/Data/Teams.json` לתוך ה-Content Browser ← בחר `UltrasTeamRow`. אחר כך גרור את `BarDialogue.json` ← בחר `BarDialogueRow`
4. **Game Instance:** צור Blueprint חדש מסוג `UltrasGameInstance` בשם `BP_UltrasGameInstance`, וקבע בו `TeamsTable = DT_Teams`. אחר כך עבור ל-Project Settings ← Maps & Modes ← Game Instance Class ← `BP_UltrasGameInstance`
5. **הדמות של הראש:** צור דמות ב-**MetaHuman Creator** (חינם) והכנס אותה לסצנת הבר. הוסף לה `BarDialogueComponent` וקבע `DialogueTable = DT_BarDialogue`
6. **ממשק:** צור Widget שמאזין ל-`OnLine` ומציג את הטקסט ואת הכפתורים, וקורא ל-`Continue`, `SubmitInput` או `SubmitChoice`

## הבר – נכסים מוכנים (Fab.com)
- חפש ב-Fab: "pub interior" / "bar environment". יש הרבה סביבות בר מציאותיות בחינם או בזול
- אנימציות של אנשים בבר (ישיבה, שתייה, דיבור): Mixamo או Fab

## השלבים הבאים
1. ✅ פרופיל, דרגות ומשטרה
2. ✅ מערכת דיאלוג + תסריט הבר
3. ⏳ עורך בגדים לכל ארגון
4. ⏳ יום משחק: תפילין ← צעדה ← בידוק ← יציע
5. ⏳ מנוע התוף + סנכרון של הקהל והמצלמה
6. ⏳ טלפון ורשתות + טראש טוק
