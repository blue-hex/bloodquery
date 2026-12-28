// Pinned JuliaBinaryWrappers release artifacts. SHA-256 from each upstream Artifacts.toml.
#if defined(__APPLE__) && defined(__aarch64__)
static const Archive pkg_OpenSSL={"a4bd742ec44327523397f27d4dd956ab1db6bb75de347a5aaa68c9e12f84d786",
    "https://github.com/JuliaBinaryWrappers/OpenSSL_jll.jl/releases/download/OpenSSL-v3.5.1001+0/OpenSSL.v3.5.1001.aarch64-apple-darwin.tar.gz",
    "lib/libssl.3.dylib lib/libcrypto.3.dylib"};
static const Archive pkg_LibPQ={"80e424c87867bc4a25b870a3c99bd9ec7d7eac3465a9b3988e4a59258b0e69e5",
    "https://github.com/JuliaBinaryWrappers/LibPQ_jll.jl/releases/download/LibPQ-v16.16.0+0/LibPQ.v16.16.0.aarch64-apple-darwin.tar.gz",
    "lib/libpq.5.dylib"};
static const Archive pkg_Zlib={"e9a876a973ac57c587ead68282a843adebc1728b594b740e1a6e7cddd5397251",
    "https://github.com/JuliaBinaryWrappers/Zlib_jll.jl/releases/download/Zlib-v1.4.3/Zlib.v1.4.3.aarch64-apple-darwin20.tar.gz",
    "lib/libz.1.dylib lib/libz.1.4.dylib"};
static const Archive pkg_MariaDB_Connector_C={"65622c12e7d6c91165705662ece7a484a585b2e1178b305417240e38b035e597",
    "https://github.com/JuliaBinaryWrappers/MariaDB_Connector_C_jll.jl/releases/download/MariaDB_Connector_C-v3.4.9+1/MariaDB_Connector_C.v3.4.9.aarch64-apple-darwin.tar.gz",
    "lib/mariadb/libmariadb.3.dylib lib/mariadb/plugin"};
static const Archive pkg_DuckDB={"c1c3d66655448fdf90b3e8c07a5cb851aa59bd96b4f3349c3d86ffe29ed93aef",
    "https://github.com/JuliaBinaryWrappers/DuckDB_jll.jl/releases/download/DuckDB-v2.0.1+0/DuckDB.v2.0.1.aarch64-apple-darwin.tar.gz",
    "lib/libduckdb.dylib"};
static const Archive pkg_hiredis={"066d28a78610fd59275603d17a1e0c3e6e46f872df6e008642854649c7aa1bd1",
    "https://github.com/JuliaBinaryWrappers/hiredis_jll.jl/releases/download/hiredis-v1.4.1+0/hiredis.v1.4.1.aarch64-apple-darwin.tar.gz",
    "lib/libhiredis.1.4.0.dylib"};
static const Archive pkg_Zstd={"7d5cf5b4591fb9b971dc3f7811cb66013b6be2c904687c85ea07923755790a3d",
    "https://github.com/JuliaBinaryWrappers/Zstd_jll.jl/releases/download/Zstd-v1.6.0+1/Zstd.v1.6.0.aarch64-apple-darwin.tar.gz",
    "lib/libzstd.1.dylib"};
static const Archive pkg_snappy={"c7ca9fcd46c53c428e77d6b51e165076a963c70e2dd11b171a4c234746b288f5",
    "https://github.com/JuliaBinaryWrappers/snappy_jll.jl/releases/download/snappy-v1.2.3+0/snappy.v1.2.3.aarch64-apple-darwin.tar.gz",
    "lib/libsnappy.1.dylib lib/libsnappy.1.2.2.dylib"};
static const Archive pkg_Mongoc={"4334b56ef30b849f8e28e1b4ca84ac6fe8c34b20c42f17a98f94af81dacc5f8e",
    "https://github.com/JuliaBinaryWrappers/MongoC_jll.jl/releases/download/MongoC-v1.30.8+0/MongoC.v1.30.8.aarch64-apple-darwin.tar.gz",
    "lib/libmongoc-1.0.0.dylib lib/libbson-1.0.0.dylib"};
static const Archive pkg_Libiconv={"5026ac5929ffb3f2d89681d29efc49871c10bd97b51a32bdf0a091bc4bb97e5a",
    "https://github.com/JuliaBinaryWrappers/Libiconv_jll.jl/releases/download/Libiconv-v1.18.2/Libiconv.v1.18.2.aarch64-apple-darwin20.tar.gz",
    "lib/libiconv.2.dylib"};
static const Archive pkg_unixODBC={"e2996f82b9029ee9a1d8af18d9a8c41dd57e73ea56b636da677af05b4d984f2b",
    "https://github.com/JuliaBinaryWrappers/unixODBC_jll.jl/releases/download/unixODBC-v2.3.14+0/unixODBC.v2.3.14.aarch64-apple-darwin.tar.gz",
    "lib/libodbc.2.dylib lib/libodbcinst.2.dylib"};
static const Bundle bundles[]={
    {"pg","pg-ca1938e8639f498e","lib/libpq.5.dylib",{&pkg_OpenSSL,&pkg_LibPQ}},
    {"my","my-179ee84bc3d5dea9","lib/mariadb/libmariadb.3.dylib",{&pkg_OpenSSL,&pkg_Zlib,&pkg_MariaDB_Connector_C}},
    {"duck","duck-dd5f82ff13a8917d","lib/libduckdb.dylib",{&pkg_DuckDB}},
    {"redis","redis-78a4c7c8bf2b66f3","lib/libhiredis.1.4.0.dylib",{&pkg_hiredis}},
    {"mongo","mongo-e72a4b92d5d86499","lib/libmongoc-1.0.0.dylib",{&pkg_OpenSSL,&pkg_Zstd,&pkg_snappy,&pkg_Mongoc}},
    {"odbc","odbc-2ac806f5dd4b40ff","lib/libodbc.2.dylib",{&pkg_Libiconv,&pkg_unixODBC}},
    {0}};
#elif defined(__APPLE__) && (defined(__x86_64__) || defined(_M_X64))
static const Archive pkg_OpenSSL={"113d38c26ed28cf19996d78491b0d0dbb5c73818da5992dca53177268ec85bb8",
    "https://github.com/JuliaBinaryWrappers/OpenSSL_jll.jl/releases/download/OpenSSL-v3.5.1001+0/OpenSSL.v3.5.1001.x86_64-apple-darwin.tar.gz",
    "lib/libssl.3.dylib lib/libcrypto.3.dylib"};
static const Archive pkg_LibPQ={"d631833025189bbcaaa34c38cdf14b3bb0b129788e54beafe62683807a0a74cf",
    "https://github.com/JuliaBinaryWrappers/LibPQ_jll.jl/releases/download/LibPQ-v16.16.0+0/LibPQ.v16.16.0.x86_64-apple-darwin.tar.gz",
    "lib/libpq.5.dylib"};
static const Archive pkg_Zlib={"3e0bb0b691b708c56debf67f46bb27c99a121bdbc7fd51407abe4906e8748d3f",
    "https://github.com/JuliaBinaryWrappers/Zlib_jll.jl/releases/download/Zlib-v1.4.3/Zlib.v1.4.3.x86_64-apple-darwin14.tar.gz",
    "lib/libz.1.dylib lib/libz.1.4.dylib"};
static const Archive pkg_MariaDB_Connector_C={"37426afd29d85f092cfe4fa5b11a6c24d6a6c5c71ce98617783b669c8ce87872",
    "https://github.com/JuliaBinaryWrappers/MariaDB_Connector_C_jll.jl/releases/download/MariaDB_Connector_C-v3.4.9+1/MariaDB_Connector_C.v3.4.9.x86_64-apple-darwin.tar.gz",
    "lib/mariadb/libmariadb.3.dylib lib/mariadb/plugin"};
static const Archive pkg_DuckDB={"2049a95dda682959161359e5b21ebf780e8689636d899b66cf3e5a2adde27e8c",
    "https://github.com/JuliaBinaryWrappers/DuckDB_jll.jl/releases/download/DuckDB-v2.0.1+0/DuckDB.v2.0.1.x86_64-apple-darwin.tar.gz",
    "lib/libduckdb.dylib"};
static const Archive pkg_hiredis={"c7494f339e04dcb38327db60fab1b435b6ab314363b72048a3feb804c67f55a3",
    "https://github.com/JuliaBinaryWrappers/hiredis_jll.jl/releases/download/hiredis-v1.4.1+0/hiredis.v1.4.1.x86_64-apple-darwin.tar.gz",
    "lib/libhiredis.1.4.0.dylib"};
static const Archive pkg_Zstd={"506c08d73f5f3b1623b4065d784f2bac2841b46cd7b333e76032f4d710d4b7dc",
    "https://github.com/JuliaBinaryWrappers/Zstd_jll.jl/releases/download/Zstd-v1.6.0+1/Zstd.v1.6.0.x86_64-apple-darwin.tar.gz",
    "lib/libzstd.1.dylib"};
static const Archive pkg_snappy={"3e01eea471f2c48ef2586b4815d3555fdee5fb6c2dd42d004106c98d027d4eac",
    "https://github.com/JuliaBinaryWrappers/snappy_jll.jl/releases/download/snappy-v1.2.3+0/snappy.v1.2.3.x86_64-apple-darwin.tar.gz",
    "lib/libsnappy.1.dylib lib/libsnappy.1.2.2.dylib"};
static const Archive pkg_Mongoc={"197e3af208e8da0cf44c211fbc5ae96ad0dbd5472a3e3b70b0300eee4a264169",
    "https://github.com/JuliaBinaryWrappers/MongoC_jll.jl/releases/download/MongoC-v1.30.8+0/MongoC.v1.30.8.x86_64-apple-darwin.tar.gz",
    "lib/libmongoc-1.0.0.dylib lib/libbson-1.0.0.dylib"};
static const Archive pkg_Libiconv={"7da91145b0e340c0eab4643568dde6d379db94bd245116f59d9ce8ac66d1b4ba",
    "https://github.com/JuliaBinaryWrappers/Libiconv_jll.jl/releases/download/Libiconv-v1.18.2/Libiconv.v1.18.2.x86_64-apple-darwin14.tar.gz",
    "lib/libiconv.2.dylib"};
static const Archive pkg_unixODBC={"b70da4d81130d9710c0bba07ab8acf9aa9d9fdcdb80396c2445050bd51beca0b",
    "https://github.com/JuliaBinaryWrappers/unixODBC_jll.jl/releases/download/unixODBC-v2.3.14+0/unixODBC.v2.3.14.x86_64-apple-darwin.tar.gz",
    "lib/libodbc.2.dylib lib/libodbcinst.2.dylib"};
static const Bundle bundles[]={
    {"pg","pg-29869ae2f3b9beb3","lib/libpq.5.dylib",{&pkg_OpenSSL,&pkg_LibPQ}},
    {"my","my-786944df63e897d0","lib/mariadb/libmariadb.3.dylib",{&pkg_OpenSSL,&pkg_Zlib,&pkg_MariaDB_Connector_C}},
    {"duck","duck-b3d7331868be6e4b","lib/libduckdb.dylib",{&pkg_DuckDB}},
    {"redis","redis-0730202a45332c58","lib/libhiredis.1.4.0.dylib",{&pkg_hiredis}},
    {"mongo","mongo-b4f08e79180dc1c4","lib/libmongoc-1.0.0.dylib",{&pkg_OpenSSL,&pkg_Zstd,&pkg_snappy,&pkg_Mongoc}},
    {"odbc","odbc-5b4cf2b7f9ac1cab","lib/libodbc.2.dylib",{&pkg_Libiconv,&pkg_unixODBC}},
    {0}};
#elif defined(__linux__) && defined(__GLIBC__) && defined(__aarch64__)
static const Archive pkg_OpenSSL={"46eb47d4b6992d0a6be6334f8dc8a9656ee9a78a60321bbeb873b84ccffbbe10",
    "https://github.com/JuliaBinaryWrappers/OpenSSL_jll.jl/releases/download/OpenSSL-v3.5.1001+0/OpenSSL.v3.5.1001.aarch64-linux-gnu.tar.gz",
    "lib/libssl.so.3 lib/libcrypto.so.3"};
static const Archive pkg_LibPQ={"07cfb0ebf8d6dca3443b4a3849b1e0c6deb26d11a52867cac788e7a7325bdfd8",
    "https://github.com/JuliaBinaryWrappers/LibPQ_jll.jl/releases/download/LibPQ-v16.16.0+0/LibPQ.v16.16.0.aarch64-linux-gnu.tar.gz",
    "lib/libpq.so.5 lib/libpq.so.5.16"};
static const Archive pkg_Zlib={"47c68869e4ea66405a8151c11ff53943b9affa7d8e4028e0f50a6033435ef8d9",
    "https://github.com/JuliaBinaryWrappers/Zlib_jll.jl/releases/download/Zlib-v1.4.3/Zlib.v1.4.3.aarch64-linux-gnu.tar.gz",
    "lib/libz.so.1 lib/libz.so.1.4"};
static const Archive pkg_MariaDB_Connector_C={"4af811d4190674c71ce2cc71a8501aab710b5ecb646154d7ad27fb15f6ed7896",
    "https://github.com/JuliaBinaryWrappers/MariaDB_Connector_C_jll.jl/releases/download/MariaDB_Connector_C-v3.4.9+1/MariaDB_Connector_C.v3.4.9.aarch64-linux-gnu.tar.gz",
    "lib/mariadb/libmariadb.so.3 lib/mariadb/plugin"};
static const Archive pkg_DuckDB={"eb281f16a5dbc138edd6e183b962e9e2096a5179452bd8d9019d96f009e94b93",
    "https://github.com/JuliaBinaryWrappers/DuckDB_jll.jl/releases/download/DuckDB-v2.0.1+0/DuckDB.v2.0.1.aarch64-linux-gnu-cxx11.tar.gz",
    "lib/libduckdb.so"};
static const Archive pkg_hiredis={"7fdd359ad4bace5927eea188705e8b33b95eba977508173671e5de9fc94265ee",
    "https://github.com/JuliaBinaryWrappers/hiredis_jll.jl/releases/download/hiredis-v1.4.1+0/hiredis.v1.4.1.aarch64-linux-gnu.tar.gz",
    "lib/libhiredis.so.1.4.0"};
static const Archive pkg_Zstd={"4d9206874b78706f1df88e316595231a71b903bd765dabf127f4d0d57a39a2bc",
    "https://github.com/JuliaBinaryWrappers/Zstd_jll.jl/releases/download/Zstd-v1.6.0+1/Zstd.v1.6.0.aarch64-linux-gnu.tar.gz",
    "lib/libzstd.so.1 lib/libzstd.so.1.6.0"};
static const Archive pkg_snappy={"9be0f3d16bdb38f06ae4599c4eb7e9023eec3be7d9d1f91d4cad6b3bd942a7bc",
    "https://github.com/JuliaBinaryWrappers/snappy_jll.jl/releases/download/snappy-v1.2.3+0/snappy.v1.2.3.aarch64-linux-gnu-cxx11.tar.gz",
    "lib/libsnappy.so.1 lib/libsnappy.so.1.2.2"};
static const Archive pkg_Mongoc={"a01ccb871e9124ce05f3dd57ea8226b9142e22c614835acb94a0e96ce7630856",
    "https://github.com/JuliaBinaryWrappers/MongoC_jll.jl/releases/download/MongoC-v1.30.8+0/MongoC.v1.30.8.aarch64-linux-gnu.tar.gz",
    "lib/libmongoc-1.0.so.0 lib/libmongoc-1.0.so.0.0.0 lib/libbson-1.0.so.0 lib/libbson-1.0.so.0.0.0"};
static const Archive pkg_nghttp2={"4130de4caea413f807fcd499798b9afea10ebb14c4ee561da260b31e181c7568",
    "https://github.com/JuliaBinaryWrappers/nghttp2_jll.jl/releases/download/nghttp2-v1.72.0+0/nghttp2.v1.72.0.aarch64-linux-gnu.tar.gz",
    "lib/libnghttp2.so.14 lib/libnghttp2.so.14.31.0"};
static const Archive pkg_LibSSH2={"60c0f0f8669deb1fc357c9d89b24b063a5ffa1ed76df94918a6c6db94fe15be5",
    "https://github.com/JuliaBinaryWrappers/LibSSH2_jll.jl/releases/download/LibSSH2-v1.11.104+0/LibSSH2.v1.11.104.aarch64-linux-gnu.tar.gz",
    "lib/libssh2.so.1 lib/libssh2.so.1.0.1"};
static const Archive pkg_LibCURL={"c06803ee2318fa372b399cd2a3825e357583845d48aa67802a6e09e4a1b6eccf",
    "https://github.com/JuliaBinaryWrappers/LibCURL_jll.jl/releases/download/LibCURL-v8.24.0+0/LibCURL.v8.24.0.aarch64-linux-gnu.tar.gz",
    "lib/libcurl.so.4 lib/libcurl.so.4.8.0"};
static const Archive pkg_unixODBC={"49320c5e4c01fdc9ff28387bacf5ad3ba4a69d4a24f1e4695988d38082c397b4",
    "https://github.com/JuliaBinaryWrappers/unixODBC_jll.jl/releases/download/unixODBC-v2.3.14+0/unixODBC.v2.3.14.aarch64-linux-gnu.tar.gz",
    "lib/libodbc.so.2 lib/libodbc.so.2.0.0 lib/libodbcinst.so.2 lib/libodbcinst.so.2.0.0"};
static const Bundle bundles[]={
    {"pg","pg-c6eb90729e27ee24","lib/libpq.so.5",{&pkg_OpenSSL,&pkg_LibPQ}},
    {"my","my-8636afae2146e8f4","lib/mariadb/libmariadb.so.3",{&pkg_OpenSSL,&pkg_Zlib,&pkg_MariaDB_Connector_C}},
    {"duck","duck-9fbf46e39de408ce","lib/libduckdb.so",{&pkg_DuckDB}},
    {"redis","redis-926c07fd5076736f","lib/libhiredis.so.1.4.0",{&pkg_hiredis}},
    {"mongo","mongo-e5953dc05263f1bf","lib/libmongoc-1.0.so.0",{&pkg_OpenSSL,&pkg_Zstd,&pkg_snappy,&pkg_Mongoc}},
    {"http","http-c96313bf99d1915e","lib/libcurl.so.4",{&pkg_OpenSSL,&pkg_Zlib,&pkg_Zstd,&pkg_nghttp2,&pkg_LibSSH2,&pkg_LibCURL}},
    {"odbc","odbc-4fd42bea7f4c5685","lib/libodbc.so.2",{&pkg_unixODBC}},
    {0}};
#elif defined(__linux__) && defined(__GLIBC__) && (defined(__x86_64__) || defined(_M_X64))
static const Archive pkg_OpenSSL={"f8654623e774858f4a485e934978881a6f02d8f2639d9a0ee2166393376d6a72",
    "https://github.com/JuliaBinaryWrappers/OpenSSL_jll.jl/releases/download/OpenSSL-v3.5.1001+0/OpenSSL.v3.5.1001.x86_64-linux-gnu.tar.gz",
    "lib/libssl.so.3 lib/libcrypto.so.3"};
static const Archive pkg_LibPQ={"22c73e144b6bd5ecbb9e49deeae3cfba4884244f246a980dc2d330cf255e655e",
    "https://github.com/JuliaBinaryWrappers/LibPQ_jll.jl/releases/download/LibPQ-v16.16.0+0/LibPQ.v16.16.0.x86_64-linux-gnu.tar.gz",
    "lib/libpq.so.5 lib/libpq.so.5.16"};
static const Archive pkg_Zlib={"de153337e773cade87ab993e2ffc0af13ce06da8975f0553636e7bffde2432b2",
    "https://github.com/JuliaBinaryWrappers/Zlib_jll.jl/releases/download/Zlib-v1.4.3/Zlib.v1.4.3.x86_64-linux-gnu.tar.gz",
    "lib/libz.so.1 lib/libz.so.1.4"};
static const Archive pkg_MariaDB_Connector_C={"9b391d3639524ecba9dfc9aad0e85c9548d2109a9d8e13b9fea060551105b7ff",
    "https://github.com/JuliaBinaryWrappers/MariaDB_Connector_C_jll.jl/releases/download/MariaDB_Connector_C-v3.4.9+1/MariaDB_Connector_C.v3.4.9.x86_64-linux-gnu.tar.gz",
    "lib/mariadb/libmariadb.so.3 lib/mariadb/plugin"};
static const Archive pkg_DuckDB={"1caa368f796ff1f0d6c852e720c31843a52ca765d6c28a8c41671b183b923951",
    "https://github.com/JuliaBinaryWrappers/DuckDB_jll.jl/releases/download/DuckDB-v2.0.1+0/DuckDB.v2.0.1.x86_64-linux-gnu-cxx11.tar.gz",
    "lib/libduckdb.so"};
static const Archive pkg_hiredis={"3847ac07d08ea9cd3fb32de5a7a8781fa3872c5d83371ce16a58ae3e7ae4129a",
    "https://github.com/JuliaBinaryWrappers/hiredis_jll.jl/releases/download/hiredis-v1.4.1+0/hiredis.v1.4.1.x86_64-linux-gnu.tar.gz",
    "lib/libhiredis.so.1.4.0"};
static const Archive pkg_Zstd={"63ffcb400df48ca13ab85a8f85193b50bd056a3f7d8b6c6b2c9f14555ad25b6c",
    "https://github.com/JuliaBinaryWrappers/Zstd_jll.jl/releases/download/Zstd-v1.6.0+1/Zstd.v1.6.0.x86_64-linux-gnu.tar.gz",
    "lib/libzstd.so.1 lib/libzstd.so.1.6.0"};
static const Archive pkg_snappy={"0b2bca023bb9efaa528f9075c34493bfe3de08c041ed670279d4ca58471189f7",
    "https://github.com/JuliaBinaryWrappers/snappy_jll.jl/releases/download/snappy-v1.2.3+0/snappy.v1.2.3.x86_64-linux-gnu-cxx11.tar.gz",
    "lib/libsnappy.so.1 lib/libsnappy.so.1.2.2"};
static const Archive pkg_Mongoc={"1b8e9a5a403201d1052b8c9d7b0dc0fd56458fd9c2b538557f6878a98ed4d172",
    "https://github.com/JuliaBinaryWrappers/MongoC_jll.jl/releases/download/MongoC-v1.30.8+0/MongoC.v1.30.8.x86_64-linux-gnu.tar.gz",
    "lib/libmongoc-1.0.so.0 lib/libmongoc-1.0.so.0.0.0 lib/libbson-1.0.so.0 lib/libbson-1.0.so.0.0.0"};
static const Archive pkg_nghttp2={"296ca185fc8cb4fac51ab0fb148808f2cf52f0cfca6cc9fe160e561743225ece",
    "https://github.com/JuliaBinaryWrappers/nghttp2_jll.jl/releases/download/nghttp2-v1.72.0+0/nghttp2.v1.72.0.x86_64-linux-gnu.tar.gz",
    "lib/libnghttp2.so.14 lib/libnghttp2.so.14.31.0"};
static const Archive pkg_LibSSH2={"a20c5a05ea27535f5a3bbe7689bfe0a26c00c9476b41a9653e0b0992904bc005",
    "https://github.com/JuliaBinaryWrappers/LibSSH2_jll.jl/releases/download/LibSSH2-v1.11.104+0/LibSSH2.v1.11.104.x86_64-linux-gnu.tar.gz",
    "lib/libssh2.so.1 lib/libssh2.so.1.0.1"};
static const Archive pkg_LibCURL={"04802a21298dad8c211fd07d4d776cc2c9c6401d186b66c045365686911067a7",
    "https://github.com/JuliaBinaryWrappers/LibCURL_jll.jl/releases/download/LibCURL-v8.24.0+0/LibCURL.v8.24.0.x86_64-linux-gnu.tar.gz",
    "lib/libcurl.so.4 lib/libcurl.so.4.8.0"};
static const Archive pkg_unixODBC={"3b8c07145d7f1d4dff4d0e8e4b9c74869bdb818d0eb6e86f191d09d4a22e040d",
    "https://github.com/JuliaBinaryWrappers/unixODBC_jll.jl/releases/download/unixODBC-v2.3.14+0/unixODBC.v2.3.14.x86_64-linux-gnu.tar.gz",
    "lib/libodbc.so.2 lib/libodbc.so.2.0.0 lib/libodbcinst.so.2 lib/libodbcinst.so.2.0.0"};
static const Bundle bundles[]={
    {"pg","pg-10f82ff50afd4e8d","lib/libpq.so.5",{&pkg_OpenSSL,&pkg_LibPQ}},
    {"my","my-8c511960b3bc836f","lib/mariadb/libmariadb.so.3",{&pkg_OpenSSL,&pkg_Zlib,&pkg_MariaDB_Connector_C}},
    {"duck","duck-b171c260a7073ddd","lib/libduckdb.so",{&pkg_DuckDB}},
    {"redis","redis-be2be47f65be0fe5","lib/libhiredis.so.1.4.0",{&pkg_hiredis}},
    {"mongo","mongo-4b128bd64d423266","lib/libmongoc-1.0.so.0",{&pkg_OpenSSL,&pkg_Zstd,&pkg_snappy,&pkg_Mongoc}},
    {"http","http-3e7edf0facf5261c","lib/libcurl.so.4",{&pkg_OpenSSL,&pkg_Zlib,&pkg_Zstd,&pkg_nghttp2,&pkg_LibSSH2,&pkg_LibCURL}},
    {"odbc","odbc-82b1263cbd42764a","lib/libodbc.so.2",{&pkg_unixODBC}},
    {0}};
#elif defined(_WIN32) && (defined(__x86_64__) || defined(_M_X64))
static const Archive pkg_OpenSSL={"d91c4be373717c76f707d872c30ae016659ae4eaabbf9b4e3a4910066adb3d74",
    "https://github.com/JuliaBinaryWrappers/OpenSSL_jll.jl/releases/download/OpenSSL-v3.5.1001+0/OpenSSL.v3.5.1001.x86_64-w64-mingw32.tar.gz",
    "bin/libssl-3-x64.dll bin/libcrypto-3-x64.dll"};
static const Archive pkg_LibPQ={"a3f12e50e8f4ade6abdfbc9985e4c0c81da0d90424620f21e786c55b2455644d",
    "https://github.com/JuliaBinaryWrappers/LibPQ_jll.jl/releases/download/LibPQ-v16.16.0+0/LibPQ.v16.16.0.x86_64-w64-mingw32.tar.gz",
    "bin/libpq.dll"};
static const Archive pkg_Zlib={"39eeb90cb39d7069e6c5808142be6144f4b6679c5bbd3edf7d5fa67fa4a967e6",
    "https://github.com/JuliaBinaryWrappers/Zlib_jll.jl/releases/download/Zlib-v1.4.3/Zlib.v1.4.3.x86_64-w64-mingw32.tar.gz",
    "bin/libz.dll"};
static const Archive pkg_MariaDB_Connector_C={"40c046234050baa78428f71ede80cb74f128a323f05e74fbbfc62596ee2d377b",
    "https://github.com/JuliaBinaryWrappers/MariaDB_Connector_C_jll.jl/releases/download/MariaDB_Connector_C-v3.4.9+1/MariaDB_Connector_C.v3.4.9.x86_64-w64-mingw32.tar.gz",
    "bin/libmariadb.dll"};
static const Archive pkg_GCC={"734634378097e885c08f9ebc88c630e0792d75530cf9ada7191f9967ca8fc90c",
    "https://github.com/JuliaBinaryWrappers/CompilerSupportLibraries_jll.jl/releases/download/CompilerSupportLibraries-v1.5.9/CompilerSupportLibraries.v1.5.9.x86_64-w64-mingw32-libgfortran5.tar.gz",
    "bin/libgcc_s_seh-1.dll bin/libwinpthread-1.dll bin/libstdc++-6.dll"};
static const Archive pkg_DuckDB={"a50ecf7b7fef1142c0ba07140c358794ebf658db20aa412c1d2374ebed35cc96",
    "https://github.com/JuliaBinaryWrappers/DuckDB_jll.jl/releases/download/DuckDB-v2.0.1+0/DuckDB.v2.0.1.x86_64-w64-mingw32-cxx11.tar.gz",
    "bin/libduckdb.dll"};
static const Archive pkg_Zstd={"c8d68aa4b9e68cb908732d01c8fc5ea6f02c812f125cd9eac9a08882f6b1ba56",
    "https://github.com/JuliaBinaryWrappers/Zstd_jll.jl/releases/download/Zstd-v1.6.0+1/Zstd.v1.6.0.x86_64-w64-mingw32.tar.gz",
    "bin/libzstd-1.dll"};
static const Archive pkg_snappy={"c7b97e04014cdf16289eabd048ea22029b9ae747ae26a73ba7ff225f754af4c6",
    "https://github.com/JuliaBinaryWrappers/snappy_jll.jl/releases/download/snappy-v1.2.3+0/snappy.v1.2.3.x86_64-w64-mingw32-cxx11.tar.gz",
    "bin/libsnappy.dll"};
static const Archive pkg_Mongoc={"a8c0a6531b7ec325e5de1c0738df233adcbbc29765e761054295e55a598e86f2",
    "https://github.com/JuliaBinaryWrappers/MongoC_jll.jl/releases/download/MongoC-v1.30.8+0/MongoC.v1.30.8.x86_64-w64-mingw32.tar.gz",
    "bin/libmongoc-1.0.dll bin/libbson-1.0.dll"};
static const Archive pkg_nghttp2={"8e987d53c224f80c7ab2febb743038edfe21efc382d3ae4f6a8b57f9fc76fb66",
    "https://github.com/JuliaBinaryWrappers/nghttp2_jll.jl/releases/download/nghttp2-v1.72.0+0/nghttp2.v1.72.0.x86_64-w64-mingw32.tar.gz",
    "bin/libnghttp2-14.dll"};
static const Archive pkg_LibSSH2={"6daca0b822da0c4db8a4b8e6b5a9e5f7883178197a0bcce3f619b3907205ae96",
    "https://github.com/JuliaBinaryWrappers/LibSSH2_jll.jl/releases/download/LibSSH2-v1.11.104+0/LibSSH2.v1.11.104.x86_64-w64-mingw32.tar.gz",
    "bin/libssh2.dll"};
static const Archive pkg_LibCURL={"70976eb932eddf0d4314aa84b63e5c4510ce0da76e7240941bb2389f8979bf2e",
    "https://github.com/JuliaBinaryWrappers/LibCURL_jll.jl/releases/download/LibCURL-v8.24.0+0/LibCURL.v8.24.0.x86_64-w64-mingw32.tar.gz",
    "bin/libcurl-4.dll"};
static const Bundle bundles[]={
    {"pg","pg-b5957e0b3447fbc5","bin/libpq.dll",{&pkg_OpenSSL,&pkg_LibPQ}},
    {"my","my-1e581402bafe4727","bin/libmariadb.dll",{&pkg_Zlib,&pkg_MariaDB_Connector_C}},
    {"duck","duck-ef0a5e33ffc762c8","bin/libduckdb.dll",{&pkg_GCC,&pkg_DuckDB}},
    {"mongo","mongo-83ff45720f15a12c","bin/libmongoc-1.0.dll",{&pkg_GCC,&pkg_OpenSSL,&pkg_Zstd,&pkg_snappy,&pkg_Mongoc}},
    {"http","http-6ea2027090f78d4f","bin/libcurl-4.dll",{&pkg_Zlib,&pkg_Zstd,&pkg_nghttp2,&pkg_LibSSH2,&pkg_LibCURL}},
    {0}};
#else
static const Bundle bundles[]={{0}};
#endif
