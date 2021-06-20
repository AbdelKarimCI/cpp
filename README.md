# Facturation multi-plateforme en C++20

Ce dépôt propose un ensemble cohérent d'applications de facturation (clients, produits, factures, lignes de facture) réalisées en C++20 en s'appuyant uniquement sur des technologies disponibles au 20 juin 2021. L'objectif est de montrer comment capitaliser sur les nouveautés du langage et sur un éventail de frameworks pour couvrir plusieurs formes d'applications : console, API HTTP, serveur web orienté UI, et client desktop Qt.

## Points clés

- **C++20** : concepts, `std::format`, `std::ranges`, `std::jthread`, `std::chrono` calendaire… exploités dans tout le code.
- **Domaine partagé** : bibliothèque `invoice_core` avec dépôt en mémoire thread-safe, service métier et jeux de données de démonstration.
- **Applications incluses**
  - `invoice_console` : interface CLI interactive avec rafraîchissement automatique grâce à `std::jthread`.
  - `invoice_api` : API REST JSON (Boost.Asio/Beast) fournissant clients et factures.
  - `invoice_web` : serveur HTML léger (Boost.Asio/Beast) affichant un tableau de bord réactif.
  - `invoice_desktop` : application Qt Widgets pour Windows/macOS/Linux (Qt 5.12+).
- **Tests** : suite minimale (`invoice_tests`) illustrant l'utilisation des ranges pour valider des cas métiers.

## Organisation du projet

```
.
├── CMakeLists.txt          # Racine CMake (C++20 obligatoire)
├── libs/invoice            # Bibliothèque métier partagée
├── apps                    # Applications (console, API, web, desktop)
├── tests                   # Tests fonctionnels simples
└── docs                    # Notes d'historique en plusieurs langues
```

### Bibliothèque `invoice_core`

- Entités (`Client`, `Product`, `Invoice`, `InvoiceLine`) avec calculs agrégés.
- Concept `invoice::repository` validant toute implémentation de dépôt.
- `invoice::InMemoryRepository` : dépôt thread-safe basé sur `std::shared_mutex`.
- `invoice::InvoiceService` : façade métier avec formatage, agrégations et outils de filtrage (`std::ranges`).
- `invoice::sample::load_into` : graines de données déterministes pour tous les scénarios.

## Compilation

Le projet utilise CMake ≥ 3.19.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Options utiles :

- `-DBUILD_CONSOLE_APP=OFF`, `-DBUILD_API_APP=OFF`, etc. pour restreindre les cibles.
- `-DBUILD_DESKTOP_APP=ON` pour activer la cible Qt (cf. dépendances).

### Dépendances externes

- **Boost 1.74+** (Asio & Beast) pour `invoice_api` et `invoice_web`.
- **Qt 5.12+ Widgets** pour `invoice_desktop` (désactivé par défaut).
- Un compilateur compatible C++20 (MSVC 19.28+, GCC 10+, Clang 11+).

### Exemples d'exécution

#### Console

```bash
cmake --build build --target invoice_console
./build/apps/console/invoice_console
```

Fonctionnalités : menu interactif, formatage des factures (`std::format`), rafraîchissement automatique via `std::jthread`.

#### API REST

```bash
cmake --build build --target invoice_api
./build/apps/api/invoice_api 8080
```

Endpoints disponibles :

- `GET /health`
- `GET /api/clients`
- `GET /api/clients/{id}`
- `GET /api/invoices`
- `GET /api/invoices/{id}`

#### Tableau de bord web

```bash
cmake --build build --target invoice_web
./build/apps/web/invoice_web 8081
```

Accéder ensuite à `http://localhost:8081` pour visualiser les totaux et factures.

#### Desktop Qt

```bash
cmake -S . -B build-desktop -DBUILD_DESKTOP_APP=ON -DCMAKE_PREFIX_PATH="chemin/vers/Qt"
cmake --build build-desktop --target invoice_desktop
```

L'application affiche les totaux par client et les factures dans des tables Qt Widgets.

#### Tests

```bash
cmake --build build --target invoice_tests
ctest --test-dir build
```

## Technologies mises en avant (≤ juin 2021)

- C++20 : concepts, ranges, chrono calendaire, `std::format`, `std::jthread`.
- Boost.Asio & Boost.Beast (1.74, 2020) pour la pile réseau.
- Qt 5.12 (2018) pour l'interface graphique multiplateforme.
- CMake 3.19 (2020) pour la configuration multi-cibles.

## Aller plus loin

- Ajouter une persistance (SQLite/ODB, soci) en implémentant le concept `invoice::repository`.
- Étendre l'API avec POST/PUT et WebSocket (Boost.Beast, 2021) pour un suivi en temps réel.
- Porter l'interface web vers Wt 4.x ou une SPA (Emscripten + ImGui) pour d'autres approches C++.

## Licence

Projet distribuée sous licence MIT (à compléter selon vos besoins).

