# Connection guide

Press **+** beside the database tabs and select an engine. Paste a connection URL to fill in the form, or type the details. Every open database has its own connection and tab. Closing a tab closes its session, including any open transaction. DDL, DML and native commands can take effect immediately. Use read-only credentials for exploration, or turn on **Preview changes** to confirm everything that is not clearly a single plain read. MongoDB, Redis, Elasticsearch, InfluxDB and DynamoDB commands always ask. It is a check before running, not a permission: only the account can guarantee that nothing is written.

## First connection

Opening the picker does not download anything. When you open or test a connection, BloodQuery tries the installed client, then its versioned user cache. If both are missing, the database worker fetches the matching [JuliaBinaryWrappers](https://github.com/JuliaBinaryWrappers) releases over HTTPS. It verifies each archive against the SHA-256 pinned in [releases.h](../native/releases.h) before extracting the selected libraries. The app reuses cached clients offline. Set `BQ_OFFLINE=1` to disable automatic downloads. This does not block database connections.

| Platform | First-use support |
|---|---|
| macOS arm64 and x64 | PostgreSQL family, MySQL family, DuckDB, Redis, MongoDB and unixODBC. SQLite and HTTP use system libraries. |
| Linux glibc arm64 and x64 | Same downloads plus libcurl. Requires curl, tar, sha256sum and standard system libraries, including Kerberos for libpq. |
| Windows x64 | PostgreSQL family, MySQL family, DuckDB, MongoDB and libcurl. Uses Windows PowerShell, curl.exe and tar.exe. Redis requires hiredis.dll. |

The ODBC manager alone cannot connect to SQL Server, Cassandra, Vertica, Snowflake or Oracle. These still require a vendor driver and connection settings. Other engines may need credentials or profiles as described below.

The cache lives at `~/.bloodquery/drivers` or `%LOCALAPPDATA%\BloodQuery\drivers`. To free space or repair a damaged cache, close BloodQuery and remove the relevant version directory. The next connection downloads it again. Only the archives are checksum-verified at installation. Keep the cache private. Updated pins use new directories.

## Native paths

| Engine | What to enter | Implementation |
|---|---|---|
| SQLite | An existing or new file | System SQLite |
| PostgreSQL | URL or host, port, database, user and password | libpq, public schema |
| Amazon Redshift | URL or host, port, database, user and password | PostgreSQL protocol, public schema, SVV_TABLE_INFO |
| CockroachDB | URL or host, port, database, user and password | PostgreSQL protocol, public schema |
| Greenplum | URL or host, port, database, user and password | PostgreSQL protocol, public schema |
| MySQL | URL or host, port, database, user and password | MariaDB Connector/C or MySQL client |
| MariaDB | URL or host, port, database, user and password | Same native protocol as MySQL |

BloodQuery also recognizes existing Homebrew installations of libpq and mariadb-connector-c, Linux system libraries and Windows libpq.dll, libmariadb.dll or libmysql.dll. Leave the password empty to use a [password file](https://www.postgresql.org/docs/current/libpq-pgpass.html), or the MySQL client option file's [bloodquery] group. A password typed or pasted into the form is hidden. On macOS it is saved in the keychain. On Windows and Linux it is kept in memory until you quit.

PostgreSQL-compatible products differ in their supported SQL, authentication and system views. Redshift's grid is read-only. Compatibility with a particular server version requires testing.

## Compiled drivers

The remaining 16 adapters use the same executable in `--driver-worker` mode. Blood handles profiles, query planning, pagination and response conversion. Small C bindings load the selected client at connection time. The UI communicates through private pipes, with no local HTTP server or scripting runtime. Each open database has its own process.

| Engine | Native dependency | Behavior |
|---|---|---|
| DuckDB | DuckDB shared library | Local SQL, catalog, indexes and edits |
| SQL Server | ODBC driver for SQL Server | Default schema, T-SQL, primary-key edits |
| Oracle | Oracle ODBC | User tables and views, SQL, primary-key edits |
| Vertica | Vertica ODBC | Current schema, SQL |
| Snowflake | Snowflake ODBC | Current schema, SQL |
| Cassandra | CQL-capable ODBC driver | Keyspace tables, CQL, first 100 rows |
| MongoDB | MongoDB C Driver and BSON | Collection list, first batch of documents, Extended JSON commands |
| Redis | hiredis 1.x | SCAN with continuation, single commands such as `GET example` |
| ClickHouse | libcurl | HTTP SQL with JSONCompact, omit FORMAT |
| LibSQL | libcurl | [Turso HTTP pipeline](https://docs.turso.tech/sdk/http/reference), one statement per request |
| Cloudflare D1 | libcurl | [D1 query API](https://developers.cloudflare.com/api/d1/methods/query/) |
| Elasticsearch | libcurl | Index metadata and JSON search bodies |
| InfluxDB | libcurl | v2 bucket discovery, Flux, CSV responses |
| BigQuery | libcurl | [GoogleSQL jobs](https://cloud.google.com/bigquery/docs/reference/rest/v2/jobs/query) and dataset tables |
| Amazon Athena | libcurl with AWS SigV4 | SQL, execution polling and first result page |
| DynamoDB | libcurl with AWS SigV4 | Table metadata, paginated scan and PartiQL |

Existing Apple Silicon Homebrew installations of `duckdb`, `hiredis`, `mongo-c-driver` and `unixodbc` take precedence. DuckDB can also load from `~/.bloodquery/lib/libduckdb.dylib`.

### Profiles and changes from earlier builds

DuckDB accepts an absolute path or `:memory:`. The other drivers in this section can be set up in the form, or from a profile. To use profiles, create `~/.bloodquery/profiles.json` from [profiles.example.json](profiles.example.json). Copy only the entries you need. Enter the profile name under **Or use a saved profile**. Fields ending in `_env` name environment variables. Launch from a shell with these set if Finder does not inherit them. Do not commit credentials.

- SQL Server, Oracle, Vertica, Snowflake and Cassandra now require an ODBC connection string in `connection` or `connection_env`. For example, set `BQ_SQLSERVER_CONNECTION` to `DSN=Warehouse` with your vendor driver configured. Cassandra also needs `keyspace`.
- BigQuery now requires a current OAuth bearer token via `token_env`. The default maximum bytes billed per query is one billion. Set `maximum_bytes_billed` to change it.
- AWS requests use [libcurl signing](https://curl.se/libcurl/c/CURLOPT_AWS_SIGV4.html) with AWS_ACCESS_KEY_ID, AWS_SECRET_ACCESS_KEY and optional AWS_SESSION_TOKEN. There is no automatic credential refresh or SDK profile lookup. Athena needs a result location. Some cloud services bill for metadata or scans regardless of the preview limit.
- Use HTTPS for HTTP drivers. Plain HTTP is accepted for localhost or 127.0.0.1 with an explicit port. Redis supports Unix sockets or plain `redis://host:port/db` with separate user and password settings. Use a local tunnel for remote Redis. MongoDB takes a URI and database name.
- Manual queries may return just the first service page. HTTP replies are bounded at 8 MiB, displayed grids at 4 MiB. Native drivers can allocate additional memory. **Stop** ends the driver process, so the database has to be reconnected. It may not end the work on a remote server. Queries are not retried.

## Verification

`sh scripts/test-install.sh` checks an offline cache miss, checksum rejection, first download and offline reuse with Redis. Use `sh scripts/test-install.sh redis pg my mongo duck odbc` to load all six macOS bundles in an isolated temporary cache. The tests require GitHub access. Bundle loading was exercised on Apple Silicon.

Build with `blood build` before running the native tests. `blood test` covers Blood logic and inline edits. `sh scripts/test-driver.sh` runs a SQLite benchmark and persistence tests. `sh scripts/test-adapters.sh` needs the DuckDB shared library. With redis-server in PATH it also tests hiredis against an isolated Unix socket. Set BQ_TEST_NATIVE=1 to verify libpq and the MySQL client load. `sh scripts/test-postgres.sh` uses initdb and pg_ctl for an isolated cluster.

SQLite, PostgreSQL, DuckDB and Redis were exercised on macOS. ClickHouse, libSQL, Elasticsearch and InfluxDB used local HTTP fixtures. Other integrations still require live verification. Linux and Windows x64 passed automated builds, SQLite tests and packaged headless rendering. Remote services still need verification on those platforms.
