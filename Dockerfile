# Build environment for the Army Men sources: Wine (runs the Visual C++ 5 compiler), innoextract and 7-Zip (unpack your originals),
# Python 3 and mingw (one stub DLL). No original is stored in the image: orig/ is mounted when you run it (see README).
FROM debian:trixie-slim
ENV DEBIAN_FRONTEND=noninteractive
RUN dpkg --add-architecture i386 && apt-get update && apt-get install -y --no-install-recommends \
      wine wine32 wine64 libwine libwine:i386 python3 innoextract 7zip gcc-mingw-w64-i686 binutils ca-certificates \
    && rm -rf /var/lib/apt/lists/*
WORKDIR /repo
ENTRYPOINT ["python3", "-I", "/repo/tools/build/build_from_orig.py"]
ENV AM_ORIG=/orig AM_OUT=/out
