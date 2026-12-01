tunnel : 

le tunnel au niveau applicatif/transport (relais TCP, proxy SOCKS, tunnel HTTP(S) ou DNS)

3. Chiffrement avec clé embarquée
AES ou RC4 avec la clé stockée dans le binaire (en clair ou elle-même obfusquée). C’est très répandu dans les familles commerciales de malware (stealers, loaders). Les analystes extraient la clé par rétro-ingénierie puis déchiffrent hors ligne — c’est le travail classique de « configuration extraction ».