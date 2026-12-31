# Conan

Conan 2 is the default dependency manager. Existing configure presets select it automatically. Before `project()`, `cmake/Conan.cmake` installs the `cmake-conan` provider into the active build directory; Conan resolves requirements on the first relevant `find_package()` call.

## Configure

No separate install step is needed for normal preset use:

```powershell
cmake --preset windows-2022-msvc-debug
```

To inspect dependency resolution or generate Conan presets explicitly:

```powershell
conan install . --build=missing -pr:h=default -pr:b=default
```

The provider maps the `CPP_STARTER_USE_*` cache options to recipe options. The recipe uses `CMakeDeps` and `CMakeToolchain`; standalone install is not required for the normal configure workflow.

## Cross Builds And Tests

The ARM Cortex-M4 presets use the `armv7` Conan host configuration and avoid desktop requirements. Build tools run on the host. Catch2 is a Conan build requirement on host configurations.

For exact configure, build, and CTest commands, see [BUILD.md](../../BUILD.md). For manager selection and feature mapping, see the [dependency overview](README.md).

## GitLab CI Binary Registry

The GitLab pipeline uses the project's **native Conan registry** as persistent storage for dependency recipes and binaries. Each Linux job has a fresh `CONAN_HOME` at `.conan2/jobs/$CI_JOB_ID`; Conan configuration and authentication databases are not included in GitLab cache archives. The existing pip and ccache archives remain unchanged.

The integration is intentionally blocked initially: `CONAN_REGISTRY_COMPATIBILITY_VERIFIED` defaults to `false`, and credentials contain invalid placeholders. Jobs fail explicitly before Conan dependency builds until an administrator completes the following checks and configures CI/CD variables. Local builds and GitHub workflows are unchanged.

### Compatibility Gate

[GitLab's Conan 2 registry documentation](https://docs.gitlab.com/user/packages/conan_2_repository/) currently describes beta functionality and restrictions on project references without user/channel. This project uses unchanged ConanCenter references such as `fmt/12.2.0`; renaming or repackaging these dependencies is not supported by this integration.

Before enabling it on a self-managed installation:

1. Establish the GitLab version and consult that version's Conan 2 documentation. Confirm package registry availability, required feature flags, and that FIPS mode does not disable Conan endpoints.
2. In a disposable project, verify that Conan 2.31.2 can upload and download an unchanged ConanCenter recipe and binary through the project endpoint. Test references without user/channel, multiple package IDs, exact recipe/package revisions, and version-range lookup for tool requirements.
3. Check repeated and concurrent publication of identical recipes/binaries. If concurrent uploads fail, leave the gate closed until publication serialization is implemented and tested; do not ignore upload errors.
4. Verify read/write deploy-token permissions and a separate read-only token that cannot upload.
5. Only after these checks pass, set `CONAN_REGISTRY_COMPATIBILITY_VERIFIED=true` in GitLab CI/CD variables.

If the installation cannot support these operations, do not enable the integration. An administrator-approved GitLab upgrade or a separately approved design change is needed; there is no Generic Packages fallback.

### Credentials and Trust

Configure these variables in **Settings > CI/CD > Variables**, replacing the dummy values through GitLab settings, not in source:

| Variables | Configuration |
|---|---|
| `CONAN_REGISTRY_WRITE_USERNAME`, `CONAN_REGISTRY_WRITE_TOKEN` | Deploy-token username and token with both `read_package_registry` and `write_package_registry`. Protect these variables; mask/hide the token. Available only to trusted publishing contexts. |
| `CONAN_REGISTRY_READ_USERNAME`, `CONAN_REGISTRY_READ_TOKEN` | Separate deploy-token username and token with only `read_package_registry`. Supply only where private package reads are authorized; mask/hide the token. |
| `CONAN_REGISTRY_COMPATIBILITY_VERIFIED` | Set to `true` only after the compatibility checks above. |

Protected branch pipelines from push, web, schedule, API, trigger, and downstream/parent pipeline sources use writer credentials. Other contexts, including merge requests, unprotected branches, tags, and unknown sources, use only reader credentials and skip publication. Trusted writer jobs do not need reader credentials.

**GitLab variable protection and project permissions are the security boundary**, not the helper's environment-variable checks. Restrict pipeline-variable overrides and who may trigger protected pipelines. Do not make writer credentials available to merge request pipelines. Never expose private reader credentials to arbitrary fork code; if authorized read access is unavailable, the job fails rather than falling back to writer credentials. Authentication is required by this integration even when the registry permits anonymous reads.

The remote URL is derived from `CI_API_V4_URL` and `CI_PROJECT_ID`:

```text
https://<gitlab-host>/api/v4/projects/<project-id>/packages/conan
```

HTTPS with certificate verification is required. Install a corporate CA through the runner's trusted certificate configuration if necessary; do not disable TLS verification.

### Dependency and Publication Lifecycle

The shared Linux setup pins Conan to 2.31.2, validates configuration, registers the GitLab remote first, and authenticates non-interactively with strict failure checking. The job home must be empty; the helper will not overwrite a restored/shared Conan cache. Failed setup must be retried in a new job, not by deleting unrelated cache data.

The existing CMake provider still performs dependency installation with `--build=missing`. Conan can reuse matching GitLab or upstream binaries, building only missing packages. This is not a forced rebuild of every upstream package. Compiler, build type, architecture, standard, options, and revisions remain part of Conan's normal package identity.

GitLab jobs disable Conan's skipped-binary optimization so that dependencies in the resolved graph are materialized. After each successful project configure, trusted jobs upload **all recipes, binary packages, and revisions in the isolated job cache**, including upstream downloads, header-only packages, transitive dependencies, test requirements, and build tools. This includes requirements needed to compile dependencies when they are built. It does not expand unrelated packages or the build graphs of upstream binaries that Conan reuses.

Publication happens in the required job script **before the application's build and tests**, not in `after_script`. Consequently, upload errors fail the job, while published dependencies remain reusable even if the later application build fails. Read-only jobs execute the same publication step as an explicit no-op. No forced overwrites or Conan 1 `--all` flags are used.

Core/compiler jobs, Slint, static analysis, and ARM debug/release all use this lifecycle. ARM remains build-only. apt packages, Python packages, Rust inputs, FetchContent sources, and directly downloaded toolchains are not Conan registry artifacts.

### Validation and Operations

Run the [GitLab registry checks in BUILD.md](../../BUILD.md#gitlab-conan-registry-validation) before rollout. A passing local unit test or an upload log alone does not establish server compatibility or a usable binary cache.

For a cold/warm check, use a protected pipeline to populate a disposable registry project, then retry the same configuration in a **new job** with an empty Conan home. Compare identical recipe revisions and package IDs; matching binaries must download from GitLab without missing-binary source builds. Upstream recipe updates or version-range changes can legitimately require new binaries. Check remote package revisions against the materialized local cache, including build tools and tests, then exercise the complete existing matrix.

Registry authentication, lookup, and upload failures are fatal; inspect Conan diagnostics above the helper's error. Conan's missing-package behavior can legitimately fall back to upstream recipes/binaries or source builds. It must not be used to hide authentication failures. If the registry is unreachable, restore service rather than disabling checks.

Registry storage persists independently of GitLab cache eviction. Monitor capacity for multiple compilers. Agree on retention with the administrator without deleting revisions needed by active configurations. No remote deletion or retention automation is included. Old GitLab `.conan2/` cache archives are no longer restored and may expire naturally.
