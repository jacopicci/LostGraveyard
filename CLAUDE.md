# Lost in the Graveyard: regole per Claude
Progetto Unreal Engine 5.8 di un corso. Lavori nell'editor con gli strumenti di unreal-mcp.

- Rispondi in italiano. Prima di creare qualcosa, controlla se esiste già.
- Solo Blueprint: non scrivere e non modificare il C++ (cartella Source) né i file di Config.
- Gli asset del gioco sono in Content/LostGraveyard: Core, Characters (Player, Zombies), Items, Gameplay, UI.
- Il livello del gioco è L_Graveyard, in Content/Levels.
- Prefissi: BP_ Blueprint, BI_ interfacce, AIC_ AI Controller, ABP_ Animation Blueprint, AM_ Montage,
  AS_ animazioni, DA_ Data Asset, DT_ Data Table, F_ Structure, E_ Enum, WBP_ widget, IA_ e IMC_ input.
- Variabili in PascalCase, le booleane con b davanti (bIsReady); ogni variabile nuova ha una Category.
- Nei grafi: nodi da sinistra a destra e un commento su ogni gruppo di nodi.
- Non cancellare e non rinominare asset o attori se la richiesta non lo dice.
- Dopo ogni modifica a un Blueprint: Compile e Save. Alla fine elenca cosa hai creato,
  cambiato e cancellato, con i nomi esatti.