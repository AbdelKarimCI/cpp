# Historique

## 2025-10-30

- Migration complète vers C++23 et CMake 3.28+ avec presets Ninja (`linux-*`, `windows-*`).
- Mise à jour des cibles réseau vers Boost.Asio/Beast 1.88 (release 2025).
- Ajout d'une intégration continue GitHub Actions (Ubuntu/Windows) exécutant `ctest`.

## 2021-06-20

- Création de la bibliothèque `invoice_core` (entités, service métier, dépôt in-memory).
- Ajout des applications `invoice_console`, `invoice_api`, `invoice_web` et `invoice_desktop`.
- Mise en place de la configuration CMake modulaire et des jeux de données d'exemple.
- Ajout de tests de validation rapides sur les totaux clients/factures.
