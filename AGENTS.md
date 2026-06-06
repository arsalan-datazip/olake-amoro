# AGENTS.md

## Cursor Cloud specific instructions

### Product overview

Apache Amoro is a lakehouse management platform. The primary runnable service is **AMS** (Amoro Management Service), which serves the Vue dashboard and REST API on port **1630**. See `README.md` and `CONTRIBUTING.md` for full build and IDE setup guidance.

### JDK requirement

**JDK 11 is required** for building and running AMS (CI uses JDK 11). JDK 17 is only needed for the `amoro-mixed-trino` module. Do not use JDK 21 for builds.

```bash
export JAVA_HOME=/usr/lib/jvm/java-11-openjdk-amd64
export PATH="$JAVA_HOME/bin:$PATH"
```

### Build

```bash
# AMS + distribution package (skip tests)
./mvnw clean package -pl amoro-ams,dist -am -DskipTests -Pjava11 -Pspark-3.5 -B -ntp

# Extract dist tarball (created under dist/target/)
tar -xzf dist/target/apache-amoro-*-bin.tar.gz
```

A full `./mvnw clean install` takes significantly longer and is what CI runs.

### AMS configuration and startup

Per `CONTRIBUTING.md`, copy and customize config before first run:

```bash
mkdir -p conf
cp dist/src/main/amoro-bin/conf/config.yaml conf/config.yaml
sed -i "s|jdbc:derby:/tmp/amoro/derby|jdbc:derby:$(pwd)/conf/derby|g" conf/config.yaml
cp conf/config.yaml amoro-*/conf/config.yaml   # after extracting dist tarball
```

Start AMS from the extracted distribution:

```bash
cd amoro-0.9-SNAPSHOT
./bin/ams.sh start-foreground
```

Default login: `admin` / `admin`. Dashboard: http://localhost:1630

Key ports: **1630** (HTTP/dashboard), **1260** (Thrift table service), **1261** (Thrift optimizing service).

### Lint and tests

| Check | Command |
|-------|---------|
| Checkstyle (all modules) | `./mvnw validate -Pjava11 -B -ntp` |
| Focused unit test | `./mvnw test -pl amoro-ams -am -Dtest=ConfigurationsTest -Pjava11 -B -ntp` |
| Frontend lint | `cd amoro-web && pnpm lint` |
| Code formatting | `dev/reformat` |

`pnpm lint` may report pre-existing style warnings/errors in the repo; Maven validate and targeted unit tests are the primary backend quality gates.

### Frontend-only development

```bash
cd amoro-web
pnpm install
pnpm dev:mock    # http://127.0.0.1:8080 with mocks
```

The dashboard is normally built into the AMS JAR via Maven (`frontend-maven-plugin`); a separate `pnpm dev` session is only needed when developing UI in isolation.

### Optional services

- **Standalone optimizer** (for self-optimizing demo): `./bin/optimizer.sh start-foreground -a thrift://127.0.0.1:1261 -p 1 -g local`
- **Docker**: not required for core dev; some integration tests pull Docker images when Docker is available.
- **Full CI build**: `./mvnw clean install -Djacoco.flink.skip=true -B -ntp -Pjava11 -Pspark-3.5`

### Gotchas

- `.mvn/jvm.config` includes `--enable-native-access=ALL-UNNAMED` (JDK 22+); it is ignored on JDK 11 via `-XX:+IgnoreUnrecognizedVMOptions`.
- AMS uses embedded Derby by default; no external database is needed for local dev.
- Rebuilding after dependency changes: the AMS process does not hot-reload Java changes — restart `./bin/ams.sh` after rebuilds.
