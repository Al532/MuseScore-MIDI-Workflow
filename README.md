# MuseScore MIDI Workflow

Un fork personnel de **MuseScore Studio 4.7.8** pour fluidifier la saisie pas à pas avec un clavier MIDI. J’y ai retrouvé quelques gestes auxquels j’étais habitué dans Sibelius, comme pouvoir agir sur tout l’accord juste après l’avoir saisi ou prolonger une note en posant une liaison de prolongation sur un silence.

## Ce qui change par rapport à MuseScore Studio 4.7.8

- **Graphie enharmonique à la saisie.** Le fork choisit comment écrire les notes jouées en tenant compte de l’armure, de la mélodie voisine et des intervalles de l’accord. Pour les instruments transpositeurs, il calcule séparément la graphie en sons réels et en sons écrits. Maintenir **Maj** pour compléter un accord conserve la graphie des notes déjà écrites.
- **Sélection de l’accord entier.** Après avoir saisi un accord, toutes ses notes restent sélectionnées même si le curseur avance. Tu peux immédiatement changer leur graphie, les copier ou les supprimer ensemble.
- **Liaison de prolongation vers un silence.** En mode de saisie pas à pas, sélectionne un silence qui suit immédiatement une note ou un accord dans la même voix, puis utilise la commande de liaison de prolongation. Le fork prolonge la note ou l’accord sur la durée du silence.
- **Correction enharmonique selon l’affichage.** En sons réels, le raccourci principal modifie les deux graphies. En sons écrits, il modifie la graphie écrite. Le menu **Outils → Graphie enharmonique** et les préférences de saisie permettent de choisir le comportement.
- **Altérations de précaution personnalisables.** Dans **Format → Style → Altérations**, règle le nombre de mesures prises en compte et l’affichage des parenthèses. Tu peux masquer un rappel automatique sur une note avec **Suppr**, puis le rétablir dans les propriétés de la tête de note. Le choix est enregistré dans la partition.

## Compiler et tester

Le guide du fork explique comment lancer les tests de gravure, générer un ZIP portable Windows avec GitHub Actions et vérifier les changements sur une partition. [Guide de compilation et de test](docs/personal.md)

Le projet est distribué sous licence GPL v3. La version officielle qui sert de base est MuseScore Studio 4.7.8. [Licence](LICENSE.txt) · [Publication officielle](https://github.com/musescore/MuseScore/releases/tag/v4.7.8)

Le travail sur la graphie des accords MIDI fait aussi l’objet d’une contribution au projet officiel. [Pull request MuseScore #35907](https://github.com/musescore/MuseScore/pull/35907)
