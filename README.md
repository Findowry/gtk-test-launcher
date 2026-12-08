# GTK Test Aracı

Saf **C (C11)** ile yazılmış; **GTK3**, **GTK4** ve **Libadwaita** pencerelerinin dekorasyon modlarını (**SSD** / **CSD**), tema uyumunu ve buton durumlarını test etmek için geliştirilmiş bir masaüstü aracıdır.

> **Not:** Bu projenin kodu tamamen bir LLM (Büyük Dil Modeli) tarafından üretilmiştir.  
readme dosyası da öyle. BU DEPO SADECE MİNİK BİR TEST AMAÇLIDIR, 10DKDA FALAN YAPTIM

---

## Neden Ayrı Alt Süreçler Kullanılıyor?

- `libgtk-3` ve `libgtk-4` aynı süreç içine birlikte bağlanamaz (sembol ve tip çakışması oluşur).
- `libadwaita`, `adw_init()` çağrıldığında kendi Adwaita CSS stilini tüm süreç genelindeki GTK4 pencerelerine uygular; bu da **saf GTK4** pencerelerinin görünümünü etkiler.
- `GTK_CSD=0` / `GTK_CSD=1` ortam değişkenleri süreç başlatılırken değerlendirilir.

Bu nedenle ana menü (`gtk-tester`) **saf GTK4** olarak çalışır ve her test penceresi `libexec/` altındaki ilgili ikiliyi izole bir alt süreç olarak başlatır. Bu sayede **tüm 5 modu aynı anda yan yana açıp karşılaştırabilirsiniz**.

---

## Gereksinimler

Derleme için aşağıdaki paketler ve araçlar gereklidir:

- `gcc` (C11 destekli)
- `make` ve `pkg-config`
- `gtk+-3.0` geliştirme dosyaları
- `gtk4` geliştirme dosyaları
- `libadwaita-1` geliştirme dosyaları


---

## Derleme

```bash
make
```

Temizleyip sıfırdan derlemek için:

```bash
make clean && make
```

Derleme sonucunda proje kökünde `./gtk-tester` ana ikilisi ve `./libexec/` altında 3 yardımcı ikili oluşur:

```text
.
├── gtk-tester                 # Saf GTK4 ana menü başlatıcısı
├── libexec/
│   ├── gtk-tester-gtk3        # GTK3 test penceresi (--ssd / --csd)
│   ├── gtk-tester-gtk4        # Saf GTK4 test penceresi (--ssd / --csd)
│   └── gtk-tester-adw         # GTK4 + Libadwaita test penceresi
├── src/
│   ├── launcher.c
│   ├── gtk3_test.c
│   ├── gtk4_test.c
│   └── adw_test.c
├── Makefile
├── LICENSE
└── README.md
```

---

## 5 Moda Nasıl Girilir?

### 1. Grafik Arayüz (Ana Menü) Üzerinden (Önerilen)

Ana uygulamayı başlatın:

```bash
./gtk-tester
```

Açılan **saf GTK4** menü penceresinde 5 buton görünür. İstediğiniz butona tıkladığınızda ilgili test penceresi otomatik olarak doğru ortam değişkenleri ve argümanlarla ayrı bir pencerede açılır:

| Menü Butonu | Açılan Pencere | Dekorasyon Türü | Arka Planda Çalıştırılan Komut |
| :--- | :--- | :--- | :--- |
| **GTK3 SSD** | GTK3 Test Penceresi | Server-Side Decorations (Pencere yöneticisi başlık çubuğu) | `GTK_CSD=0 ./libexec/gtk-tester-gtk3 --ssd` |
| **GTK3 CSD** | GTK3 Test Penceresi | Client-Side Decorations (`GtkHeaderBar`) | `GTK_CSD=1 ./libexec/gtk-tester-gtk3 --csd` |
| **GTK4 Libadwaita** | Libadwaita Test Penceresi | Client-Side Decorations (`AdwHeaderBar`) | `GTK_CSD=1 ./libexec/gtk-tester-adw` |
| **GTK4 CSD** | Saf GTK4 Test Penceresi | Client-Side Decorations (`GtkHeaderBar`) | `GTK_CSD=1 ./libexec/gtk-tester-gtk4 --csd` |
| **GTK4 SSD** | Saf GTK4 Test Penceresi | Server-Side Decorations (Pencere yöneticisi başlık çubuğu) | `GTK_CSD=0 ./libexec/gtk-tester-gtk4 --ssd` |

Aynı butona birden fazla kez basarak aynı moddan birden fazla pencere açabilirsiniz (`G_APPLICATION_NON_UNIQUE`).

---

### 2. Komut Satırından Doğrudan Mod Açma

İsterseniz ana menüyü açmadan her bir modu doğrudan terminalden başlatabilirsiniz:

#### 1) GTK3 SSD Modu
Özel başlık çubuğu atanmaz (`gtk_window_set_titlebar` çağrılmaz) ve `GTK_CSD=0` ile pencere yöneticisinden (KWin, X11 WM vb.) sunucu taraflı başlık çubuğu istenir.

```bash
GTK_CSD=0 ./libexec/gtk-tester-gtk3 --ssd
```

#### 2) GTK3 CSD Modu
Pencereye `GtkHeaderBar` atanır ve `GTK_CSD=1` ile istemci taraflı başlık çubuğu çizilir.

```bash
GTK_CSD=1 ./libexec/gtk-tester-gtk3 --csd
```

#### 3) GTK4 Libadwaita Modu
`AdwApplication`, `AdwApplicationWindow`, `AdwToolbarView` ve `AdwHeaderBar` kullanarak standart Libadwaita görünümünü açar.

```bash
GTK_CSD=1 ./libexec/gtk-tester-adw
```

#### 4) GTK4 CSD Modu
`libadwaita` olmadan saf GTK4 ile `GtkHeaderBar` oluşturur ve `GTK_CSD=1` ile istemci taraflı dekorasyon kullanır.

```bash
GTK_CSD=1 ./libexec/gtk-tester-gtk4 --csd
```

#### 5) GTK4 SSD Modu
`libadwaita` olmadan saf GTK4 penceresini özel başlık çubuğu atamadan ve `GTK_CSD=0` ile başlatır.

```bash
GTK_CSD=0 ./libexec/gtk-tester-gtk4 --ssd
```

---

### Wayland / X11 ve Tema Test İpuçları
Bu uygulama hem Wayland hem X Sunucusu desteklidir.
- **Wayland vs X11 karşılaştırması:** Herhangi bir modu X11 (veya XWayland) üzerinden denemek için başına `GDK_BACKEND=x11` ekleyebilirsiniz:
  ```bash
  GDK_BACKEND=x11 ./gtk-tester
  ```
- **Wayland üzerinde SSD notu:** GTK3 ve GTK4, Wayland üzerinde `org_kde_kwin_server_decoration_manager` protokolünü destekleyen kompozitörlerde (ör. KDE Plasma / KWin) yerel Wayland SSD çizer. Bu protokolü sunmayan (ör. yalnızca CSD destekleyen GNOME Mutter gibi) kompozitörlerde pencere yöneticisi SSD sağlamadığı için XWayland (`GDK_BACKEND=x11`) veya kompozitörün desteklediği mod kullanılır.
- **Özel GTK teması testi:** Başlatıcıyı `GTK_THEME` değişkeni ile çalıştırarak tüm modların seçtiğiniz temadaki davranışını görebilirsiniz:
  ```bash
  GTK_THEME=Adwaita:dark ./gtk-tester
  ```

**Önemli**: Özel GTK teması testi `$XDG_CONFIG_HOME/gtk-3.0/gtk.css` veya `$XDG_CONFIG_HOME/gtk-4.0/gtk.css` değiştirilip tema haline getirildiyse işe yaramaz çünkü orası önceliklidir, uygulama orayı esas alır ve GTK tema kuralını büyük ölçüde yok sayar. (duruma göre değişebilir)


---

## Açılan Test Pencerelerinde Neler Var?

Tüm test pencerelerinde GTK görünümünü, hover/active/focus durumlarını ve kenarlık stillerini test etmek için tamamen **etkisiz (no-op)** butonlar bulunur:

- **Temel stiller:** Normal Buton, Önerilen (`suggested-action`), Tehlikeli (`destructive-action`)
- **Durum ve varyantlar:** Düz Buton (`flat`), Aç/Kapat (`GtkToggleButton`), Devre Dışı (`sensitive = FALSE`)
- **Bileşik öğeler:** İkonlu Buton (`AdwButtonContent` / `GtkImage` + `GtkLabel`), Onay Kutusu (`GtkCheckButton`), Bağlı Buton Grubu (`.linked` — Sol / Orta / Sağ)
- **Libadwaita ekleri:** `.pill` stili buton
- **CSD / Libadwaita başlık çubuğu:** Etkisiz bir `Başlık Butonu`
- **Alt bilgi satırı:** Çalışan GTK / Libadwaita sürümü, aktif GDK backend (`GdkWaylandDisplay` / `GdkX11Display`) ve aktif dekorasyon modu (`SSD` / `CSD`)

---

## Lisans

Bu proje, tercihinize bağlı olarak [MIT No Attribution (MIT-0)](LICENSE) veya [WTFPL v2](LICENSE) altında **çift lisanslıdır** (`MIT-0 OR WTFPL`).
