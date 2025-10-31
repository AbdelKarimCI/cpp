# Facturation multi-plateforme en C++23

Ce dépôt illustre une suite cohérente d'applications de facturation (clients, produits, factures, lignes) construite autour d'un noyau métier C++ partageable. En 2025, le projet bascule sur C++23, adopte Boost.Asio/Beast 2025 et s'équipe de presets CMake ainsi que d'une intégration continue multi-plateforme.

## Points clés 2025

- **C++23 activé partout** : contraintes `requires`, `std::expected`, `std::ranges` et `std::format` prêts à l'emploi pour étendre le domaine.
- **Chaîne outillée modernisée** : CMake 3.28+, presets Ninja (`linux-*`, `windows-*`) et workflow GitHub Actions (Ubuntu/Windows) qui configure, construit et exécute `ctest`.
- **Pile réseau Boost 1.88 (2025)** : `invoice_api` et `invoice_web` reposent sur Asio/Beast actualisés.
- **Noyau partagé** : bibliothèque `invoice_core` avec dépôt in-memory thread-safe, service métier et données de démonstration déterministes.
- **Applications livrées**
  - `invoice_console` : CLI interactive rafraîchie en continu via `std::jthread`.
  - `invoice_api` : API REST JSON Boost.Beast, endpoints lecture-only prêts pour POST/PUT.
  - `invoice_web` : serveur HTML synchrone affichant un tableau de bord.
  - `invoice_desktop` : client Qt Widgets optionnel (Qt 5.15+ conseillé).
- **Tests** : exécution via `ctest` couvrant agrégations et invariants du domaine.

## Organisation

```
.
├── CMakeLists.txt          # Configuration racine (C++23, options des applications)
├── CMakePresets.json       # Presets Ninja Linux/Windows (Debug & Release)
├── libs/invoice            # Bibliothèque métier + données d'exemple
├── apps                    # Console / API REST / Web HTML / Desktop Qt
├── tests                   # Tests fonctionnels de validation
└── docs                    # Notes d'historique multilingues
```

### Bibliothèque `invoice_core`

- Entités (`Client`, `Product`, `Invoice`, `InvoiceLine`) avec calculs sur `std::chrono::year_month_day`.
- Concept `invoice::repository` validant toute implémentation (in-memory, SQL, etc.).
- `invoice::InMemoryRepository` thread-safe (`std::shared_mutex`) avec seeds reproductibles.
- `invoice::InvoiceService` centralise agrégations, filtrage `std::ranges` et formats ISO 8601 (`std::format`).

## Construction avec CMake Presets

Prérequis : CMake ≥ 3.28, Ninja, compilateur C++23 (MSVC 19.40+, GCC 13+, Clang 17+), Boost 1.88+ disponible sur le système.

```bash
# Linux
cmake --preset linux-release
cmake --build --preset linux-release
ctest --preset linux-release

# Windows (PowerShell)
cmake --preset windows-release
cmake --build --preset windows-release
ctest --preset windows-release
```

Options utiles : `-DBUILD_CONSOLE_APP=OFF`, `-DBUILD_API_APP=OFF`, `-DBUILD_WEB_APP=OFF`, `-DBUILD_DESKTOP_APP=ON`.

## Détails par application

- **Console** (`apps/console`) : navigation par menu, rendu formaté (`std::format`), annulation douce via `std::jthread`.
- **API REST** (`apps/api`) : endpoints `GET /health`, `/api/clients`, `/api/clients/{id}`, `/api/invoices`, `/api/invoices/{id}`. Stack Boost.Asio + Beast 1.88.
- **Serveur web** (`apps/web`) : génération HTML synchrone, même pile réseau que l'API.
- **Desktop Qt** (`apps/desktop`) : cible optionnelle, nécessite Qt Widgets 5.15+ ou 6.x (`BUILD_DESKTOP_APP=ON`).

## Intégration continue

Le workflow `.github/workflows/ci.yml` :

1. Installe Ninja (apt/Chocolatey) et g++-13 sur Ubuntu.
2. Configure via presets (`linux-release` / `windows-release`).
3. Construit puis exécute `ctest` avec `CTEST_OUTPUT_ON_FAILURE=1`.

## Pistes d'évolution

- Ajouter une implémentation `invoice::repository` persistante (SQLite, PostgreSQL) et tirer parti de `std::expected`.
- Étendre l'API vers des opérations d'écriture (POST/PUT/DELETE) avec validation côté service.
- Explorer HTTP/3 Beast ou l'intégration REST asynchrone à base de `co_await`.

## Licence

Distribué sous licence MIT.
