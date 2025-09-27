while (fscanf(fp, "%[^,],%[^,],%s\n", k.kullaniciAdi, k.sifre, k.rol) != EOF) {
        if (strcmp(k.kullaniciAdi, girilenKullaniciAdi) == 0 &&
            strcmp(k.sifre, girilenSifre) == 0 &&
            strcmp(k.rol, "kullanici") == 0) {
            bulundu = 1; // kullanici girisi basarili
            break; // donguden cik
        }
    }