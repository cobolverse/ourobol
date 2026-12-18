# The toolchain: gcobol 16 and GnuCOBOL 3.2 (Ubuntu 26.04), plus cc and make.
# docker build -t ourobol-tools tools && docker run --rm -v $PWD:/w -w /w ourobol-tools make test
FROM ubuntu:26.04
RUN apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends gcobol-16 gnucobol3 gcc make libc6-dev ca-certificates git python3 && rm -rf /var/lib/apt/lists/*
