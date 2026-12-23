FROM sdk-base
USER root
RUN apt-get update \
    && apt-get install -y --no-install-recommends clangd-16 \
    && ln -s /usr/bin/clangd-16 /usr/local/bin/clangd
USER dev
