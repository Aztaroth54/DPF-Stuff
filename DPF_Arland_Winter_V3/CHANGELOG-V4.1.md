# DPF Arland Winter V4.1 — correctifs 1.0.11

Projet original : Division Phantom France. Corrections pour la version publiée 1.0.11.

## Correctifs et équilibrage
- Conservation des sept points de capture et des deux QG. Progression des deux factions affichée, couleurs corrigées.
- Victoire : contrôle des sept bases, compteur de 600 s ; pause si base contestée, reprise si sécurisée, réinitialisation si base perdue.
- Ravitaillement : rayon du Centre ajusté ; distance minimale de récompense réduite à 50 m.
- Notifications XP d’élimination réactivées. Attribution effective au mortier à vérifier en multijoueur.
- Correction du classement des chars russes et harmonisation des coûts XP de véhicules russes via le budget virtuel WCS (T80 : 700 XP).
- Restrictions de grade M200 et chargeurs : lieutenant pour les versions standards, capitaine pour les versions avec silencieux et les chargeurs perforants.
- Tenues de neige pour les deux factions via Zagoria 89 Winter Gear et bouchons d’oreilles WCS.
- Masquage de l’action Bacon Loadout dans les arsenaux, sans retirer les dépendances nécessaires à la poêle.

## Déploiement Pterodactyl
Le fichier `Server_Config/Pterodactyl_Winter_V4.1.example.json` contient les 81 mods de la configuration de référence, dont TLL_NoFriendlyDamage. Il s’agit d’un modèle sans identifiants administrateurs, adresse publique privée, mot de passe admin ni RCON. Reporter les paramètres propres à l’hébergeur depuis une sauvegarde privée avant le démarrage. Ne pas publier les secrets.

- Mod Workshop : `158A26560CE8BE58`
- Scénario : `{3915DF3458A1BF6D}Missions/Conflict_Arland_Winter_V3_DPF.conf`
- Le blocage des dégâts alliés est une modification de la configuration serveur, pas une nouvelle publication du mod.

Les correctifs ont été validés localement sur la logique du jeu ; une validation multijoueur reste nécessaire. La publication Workshop n’entraîne pas automatiquement le redémarrage du serveur.

## Correctifs 1.0.14 - 26/12/2026
- Compatibilité du harnais NVG avec NV-System et Fortex.
- Retour de l'ASh-12 et de ses chargeurs dans l'arsenal russe (jeu).
- Version 1.0.14 validée par le Workshop. Redémarrage serveur nécessaire.

## Mise à jour locale du 01/01/2027 (non publiée)
- Retrait des décorations et camouflages de Noël des véhicules ; nouvelles peintures OTAN Black Fracture et russe rouge/noir, couverture des carrosseries corrigée.
- Carte sans neige, tenues hivernales et chars lourds Abrams/T-80 retirés ; dépendances adaptées dans Arland et DPF Vehicules.
- Pince et échelle ACE dans les deux factions ; M107A1, Desert Tech HTI et SVCh dans les arsenaux du jeu. Vayr SV-98 exclu pour incompatibilité de compilation.
- XP de construction augmentée de 10 % (10 à 11), huit panneaux « Bonne année 2027 ».
- Exemple Pterodactyl : 85 mods ; seuls les identifiants de mods publics ont été synchronisés depuis le JSON privé. Ne pas utiliser les anciens exemples Production/Test à 43 mods pour le déploiement actuel.
- Publication Workshop bloquée par les droits contributeur de DPF Vehicules ; publier cette dépendance avant Arland. Ne pas déployer le nouveau JSON avant validation des deux versions.
- Références Workshop des nouveaux équipements : ACE Wirecutters Dev (6A6B47EE931B1A21), ACE Tactical Ladder Dev (65AD7CB89F219E38), M107A1 (6878F57BD02FD297), CIE Desert Tech HTI (666E6BD9CCDFC4D9), SVCh Chukavin (82F0497073CE6269, SammyS_). Les fichiers de mods tiers ne sont pas inclus ; seuls leurs identifiants de ressources sont référencés.