# Consignes Codex

- Pour chaque modification terminée dans ce dépôt, crée un commit avec les changements de la tâche et pousse-le sur `origin/main` sans attendre une demande de push, sauf indication contraire de l’utilisateur. Pars du dernier état de `origin/main`, préserve les changements préexistants et utilise un push sans forçage.
- Déclenche les workflows GitHub Actions de test ou de build uniquement sur demande explicite de l’utilisateur.
- Pour les petites modifications dont le résultat peut être vérifié en relisant le diff, privilégie une intervention directe sur GitHub à partir de `main`. Utilise l’environnement de travail quand il faut explorer plusieurs fichiers, suivre les appels du code ou reproduire un comportement dans MuseScore.
