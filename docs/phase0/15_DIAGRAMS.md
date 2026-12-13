# 15 — Mermaid architecture diagrams

12 sơ đồ nguồn `.mmd` trong `../diagrams/`. Có thể paste nguyên file vào https://mermaid.live hoặc trình preview Mermaid. Màu viền vàng = tự làm/tự build, aqua = tùy chỉnh, xám = stock; các sơ đồ sequence/gate dùng mặc định. Các mũi tên có thể biểu thị call, data hoặc dependency như nhãn; không phải sơ đồ dây điện. Đây là conceptual model, chưa xác nhận trên phần cứng. Tầng 4 thuộc kernel space, Boot là startup path. Khi khác với FigJam overview, dùng contract hiện hành ở [08_INTERFACE_CONTRACTS](08_INTERFACE_CONTRACTS.md). Các sơ đồ thể hiện dependency sau revision quyết định Q01–Q15. Kết quả kiểm tra sơ đồ là kiểm tra tài liệu. Bằng chứng stock boot và hardware vẫn được theo dõi riêng.

## Kiến trúc tổng thể 5 tầng
[Nguồn 01_system.mmd](../diagrams/01_system.mmd)

```mermaid
flowchart LR
  subgraph Host["HOST x86-64 — Windows/WSL2 hoặc Xubuntu"]
    direction TB
    GIT["Git / GitHub<br/>Feature branch + PR"]
    KB["Cross build kernel/drivers<br/>ARCH=arm64; Kbuild + Make + DTC"]
    AB["CMake app<br/>cross ARM64 / native desktop"]
    PACK["Release manifest<br/>Image + DTB + DTBO + modules + app"]
    DB["Desktop backend<br/>SDL2; simulated metrics"]
    SDL["SDL2 desktop<br/>window + keyboard"]
    GIT --> KB --> PACK
    GIT --> AB --> PACK
    AB --> DB
  end
  subgraph B["T2 — Boot / deployment (luồng startup riêng)"]
    direction TB
    ROM["Boot ROM (SoC)"] --> EEPROM["EEPROM<br/>BOOT_ORDER USB"]
    EEPROM --> FAT["USB FAT32<br/>firmware + config + cmdline"]
    FAT --> IMG["ARM64 kernel Image + resolved DTB"]
    ROOT["USB ext4 rootfs<br/>OS Lite + libs + modules"]
    PID["systemd / udev<br/>non-root elt, 0660, manual"]
    NET["DEFERRED: Network Boot/NFS<br/>tham khảo tương lai"]
    EEPROM -. Q15 DEFERRED .-> NET
    NET -. boot files .-> IMG
  end
  subgraph PI["Raspberry Pi 4 — runtime"]
    direction TB
    subgraph A["T5 — User space / Application C"]
      direction TB
      EV["Event loop + Input policy<br/>hold 500 ms; repeat 33 ms ban đầu; release gating"]
      UI["Menu / System Monitor<br/>Clock & Timer / Hardware Test"]
      GR["Graphics library tự viết<br/>canonical RGB565 framebuffer"]
      API["Common Hardware Abstraction API"]
      PB["Pi backend<br/>fd / poll/read/write; metrics"]
      EV -->|actions| UI -->|draw calls| GR -->|frame| API
      API --> PB
      PB -->|state/time/status| EV
    end
    subgraph K["T3 — Linux kernel space"]
      direction TB
      VFS["System calls / VFS / cdev<br/>fd → fops; copy_to/from_user"]
      DT["Device Tree / OF match<br/>2 overlays: elt,buttons / elt,st7789"]
      MET["/proc, /sys, statvfs, uname, clocks"]
      subgraph D["T4 — Custom device drivers (inside kernel)"]
        direction LR
        BD["Button Driver<br/>IRQ + debounce; stable u8<br/>generation + wait queue"]
        LD["ST7789 Driver<br/>init + window + RGB565<br/>sync write/chunk"]
      end
      GPIO["gpiolib / pinctrl / IRQ core<br/>controller driver; MMIO"]
      SPI["SPI core + controller driver<br/>messages/transfers; MMIO"]
      VFS <-->|read/poll| BD
      VFS -->|write| LD
      DT -->|probe and properties| BD
      DT -->|probe and properties| LD
      BD <-->|GPIO descriptors and IRQ| GPIO
      LD -->|DC/RST| GPIO
      LD -->|SPI messages| SPI
    end
    subgraph H["T1 — Hardware"]
      direction LR
      BTN["6 buttons<br/>active-low, switch nối GND, ưu tiên pull-up nội"]
      SOCG["BCM2711 GPIO + IRQ controller"]
      CPU["Cortex-A72 + RAM<br/>interconnect"]
      SOCS["BCM2711 SPI controller<br/>FIFO/clock/shift"]
      TFT["ST7789 TFT 2.8in<br/>GRAM → panel"]
      USB["USB 64 GB + Ethernet optional"]
      PWR["5V power + common GND"]
      BTN -->|electrical edges| SOCG -->|interrupt| CPU
      CPU -->|register writes| SOCS -->|MOSI/SCLK/CS| TFT
      SOCG -->|DC/RST| TFT
    end
    PB <-->|syscall / byte count / readiness| VFS
    MET -->|metrics and time| PB
    GPIO <-->|MMIO / IRQ| SOCG
    SPI -->|MMIO| SOCS
  end
  PACK -->|SCP / install / reboot| FAT
  PACK -->|modules and app| ROOT
  USB -->|boot and filesystem media| FAT
  USB --> ROOT
  IMG -->|kernel entry| K
  IMG -->|DTB| DT
  K -->|mount rootfs| ROOT --> PID
  PID -->|exec after device readiness| EV
  NET -. NFS client if configured .-> ROOT
  API -. build alternative .-> DB
  DB -. state/time/status .-> EV
  DB <-->|SDL2 calls / keyboard events| SDL
  PWR -. power .-> CPU
  PWR -. verified supply .-> TFT
  classDef own fill:#302b19,stroke:#FACC15,color:#fff,stroke-width:2px
  classDef cfg fill:#172f30,stroke:#22D3C5,color:#fff,stroke-width:2px
  classDef stock fill:#25272c,stroke:#858991,color:#fff
  class BD,LD,EV,UI,GR,API,PB,DB,IMG,PACK own
  class EEPROM,FAT,DT,NET,KB,AB,PID,GIT cfg
  class ROM,ROOT,VFS,MET,GPIO,SPI,BTN,SOCG,CPU,SOCS,TFT,USB,PWR,SDL stock
```

## Boot / rootfs / systemd
[Nguồn 02_boot.mmd](../diagrams/02_boot.mmd)

```mermaid
flowchart TD
  P["Power ON"] --> R["Boot ROM trong BCM2711"] --> E["EEPROM bootloader"]
  E --> O{"BOOT_ORDER / boot media"}
  PRE["T03a: quyền dùng Pi + USB riêng đã xác nhận"] -. điều kiện T03b .-> U
  O -->|USB| U["USB FAT32 boot partition"]
  O -. Q15 DEFERRED, tham khảo .-> DHCP["DHCP address / boot metadata"] --> TFTP["TFTP boot files"]
  U --> F["Firmware start4.elf/fixup4.dat<br/>config.txt + cmdline.txt"]
  TFTP --> F
  F --> DT["Base DTB + overlay nếu cấu hình<br/>firmware resolves tree"]
  F --> I["ARM64 kernel8.img / explicit custom Image<br/>giữ initramfs mặc định OS"]
  DT --> K["Kernel entry, memory, buses, driver init"]
  I --> K
  K --> RT{"root= / root mount path"}
  RT -->|P0 ext4| EXT["USB root filesystem /"]
  RT -. optional NFS .-> NFS["Host exports separate ARM64 Pi rootfs<br/>NFS client in kernel"]
  EXT --> PID["PID 1 systemd"]
  NFS --> PID
  K --> DR["Built-in drivers probe<br/>or modules loaded later"]
  EXT --> MOD["/lib/modules/kernel-release"] --> DR
  DR --> DEV["cdev / devtmpfs / udev<br/>device ready, group elt, 0660"]
  PID -->|T03b stock trước G1/G2| OBS["Ghi OS, kernel, root mount và SSH"]
  OBS --> G1["Dữ liệu cho T04b / G1"]
  PID -->|hệ thống tích hợp| SVC["device dependency + bounded retry<br/>Restart=on-failure / manual"]
  DEV --> SVC --> APP["App running in user space"]
  K -. failure .-> REC["Restore known-good matched bundle<br/>backup config/Image/DTB/modules"]
  REC --> E
  classDef own fill:#302b19,stroke:#FACC15,color:#fff
  classDef cfg fill:#172f30,stroke:#22D3C5,color:#fff
  classDef stock fill:#25272c,stroke:#858991,color:#fff
  class I,DR,APP own
  class E,O,DT,F,SVC,REC,DHCP,TFTP,NFS cfg
  class P,R,U,K,RT,EXT,MOD,PID,DEV stock
```

## GPIO IRQ và debounce
[Nguồn 03_button_irq.mmd](../diagrams/03_button_irq.mmd)

```mermaid
flowchart TD
  subgraph PH["T1 — electrical"]
    SW["Switch closes/opens<br/>3.3V pull-up active-low"] --> PIN["GPIO input level<br/>GPLEV bank bit"]
    PIN --> DET["GPIO edge detection<br/>rising/falling enable + event status"]
    DET --> IC["IRQ controller / CPU exception"]
  end
  subgraph K["T3/T4 — Kernel space"]
    IC --> CORE["GPIO irqchip + generic IRQ dispatch"]
    CORE --> ISR["Registered IRQ handler<br/>minimal, no sleep"]
    ISR --> SCHED["Restart per-button delayed work<br/>debounce deadline (20 ms initial default)"]
    SCHED --> RET["Return from ISR immediately"]
    SCHED --> WORK["Deferred work when deadline due"]
    WORK --> SAMPLE["Read logical descriptor value<br/>validate generation/deadline"]
    SAMPLE --> STALE{"New edge during sample?"}
    STALE -->|yes| SCHED
    STALE -->|no| DIFF{"Stable bit differs?"}
    DIFF -->|no| NONE["No new notification"]
    DIFF -->|yes| UPDATE["Atomic state + generation update<br/>under appropriate lock"]
    UPDATE --> WAKE["Wake wait queue after publish"]
    SNAP["read: snapshot u8 + generation<br/>copy_to_user outside spinlock<br/>ack copied generation on success"]
    POLL["poll_wait + check unseen generation<br/>initial unread or changed = ready"]
    UPDATE --> SNAP
    WAKE --> POLL
    SNAP -->|ack| POLL
  end
  subgraph U["T5 — Application"]
    WAIT["poll(fd, timeout)"] --> POLL
    POLL -->|ready| READ["read(fd,1)"] --> SNAP
    SNAP -->|1-byte state| COMP["Compare old/new, resync if stalled"]
    WAIT -->|timeout| TIMER["monotonic deadlines"]
    COMP --> TIMER --> ACTION["Press/release/hold/repeat policy<br/>no replay of stale actions"]
    ACTION --> UI["Update UI if needed"] --> WAIT
  end
  DT["elt,buttons overlay<br/>six named GPIO properties, pinctrl TBD"] --> CORE
  DT --> SAMPLE
  classDef own fill:#302b19,stroke:#FACC15,color:#fff
  classDef cfg fill:#172f30,stroke:#22D3C5,color:#fff
  classDef stock fill:#25272c,stroke:#858991,color:#fff
  class ISR,SCHED,WORK,SAMPLE,STALE,DIFF,UPDATE,WAKE,SNAP,POLL,WAIT,READ,COMP,TIMER,ACTION,UI,RET,NONE own
  class DT cfg
  class SW,PIN,DET,IC,CORE stock
```

## Sequence: State + Notification
[Nguồn 04_button_sequence.mmd](../diagrams/04_button_sequence.mmd)

```mermaid
sequenceDiagram
  participant U as User / physical UP
  participant H as GPIO + IRQ hardware
  participant D as Button IRQ/debounce driver
  participant W as Wait queue + VFS
  participant A as App event loop
  A->>W: open + initial read (1 byte)
  W-->>A: 0x00, initial generation seen
  A->>W: poll(fd, timeout)
  Note over A,W: App sleeps when no pending generation
  U->>H: Press (falling edge, possible bounce)
  H->>D: IRQ on each edge
  D->>D: Restart deferred work, return ISR immediately
  Note over D: Stable for debounce interval (20 ms initial default)
  D->>D: Sample logical GPIO#59; state=0x01#59; gen++
  D->>W: Publish then wake wait queue
  W-->>A: poll readable
  A->>W: read(fd,1)
  W->>D: Snapshot state + generation
  D-->>A: 0x01#59; acknowledge only copied generation
  A->>A: UP initial action, start monotonic hold deadline
  Note over U,D: Holding button produces no additional stable transition
  A->>W: poll with timeout until next deadline
  W-->>A: timeout
  A->>A: Repeat if allowed and still held#59; no catch-up burst
  U->>H: Release (rising edge)
  H->>D: IRQ + deferred debounce
  D->>W: state=0x00#59; gen++#59; wake
  W-->>A: poll ready
  A->>W: read latest state
  W-->>A: 0x00
  A->>A: Cancel repeat
  rect rgb(40,40,40)
    Note over A,D: If App is blocked during SPI frame write:
    U->>H: Press then release several times
    H->>D: Stable changes update state/gen
    D->>W: Notifications coalesce#59; no FIFO
    A->>W: Resume, read latest snapshot
    W-->>A: 0x00 (possible unseen changes)
    A->>A: No replay#59; if held, apply release gating
  end
```

## LCD pipeline
[Nguồn 05_lcd.mmd](../diagrams/05_lcd.mmd)

```mermaid
flowchart TD
  subgraph APP["T5 — App"]
    MOD["UI module state"] --> DRAW["Graphics primitives + bitmap font"]
    DRAW --> BUF["Canonical u16 RGB565 RAM buffer<br/>clip, 320 x 240 proposed"]
    BUF --> SER["Pi backend serialize high byte first<br/>row-major, 153600 bytes if 320 x 240"]
    BUF --> SDL["Desktop backend SDL2 texture<br/>host endian conversion"]
    SER --> SYSC["write(fd, frame, exact size)"]
  end
  subgraph K["T3/T4 — Kernel"]
    SYSC --> VFS["VFS → LCD write handler"]
    VFS --> ZERO{"count = 0?"}
    ZERO -->|yes| NOOP["Return 0, no SPI command or pixel data"]
    ZERO -->|no| VALID{"Online + exact count?"}
    VALID -->|no| ERR["Return negative errno"]
    VALID -->|yes| COPY["Copy complete frame from user<br/>kernel buffer; no SPI on copy failure"]
    COPY --> LOCK["Serialize transfer / mutex"]
    LOCK --> WIN["Set CASET/RASET window<br/>logical orientation and offsets"]
    WIN --> RAMWR["RAMWR command; DC=DATA"]
    RAMWR --> CH["Chunk within max transfer/message<br/>panel CS and continuation rules"]
    CH --> CORE["spi_message / spi_transfer<br/>spi_sync / controller dispatch"]
    CORE --> CTRL["Controller driver<br/>CLK/CS/FIFO; IRQ or DMA if used"]
    CTRL --> CHECK{"All transfers successful?"}
    CHECK -->|yes| DONE["Return exact full frame count"]
    CHECK -->|no| ERR
    DT["elt,st7789 overlay → spi_device match<br/>reg, mode/speed, DC/RST/BL"] --> PROBE["Probe, resource acquire, reset/init<br/>register char dev only after ready"]
    PROBE --> VALID
    WIN --> GP["GPIO descriptors<br/>DC / RST (BL optional)"]
  end
  subgraph HW["T1 — Hardware"]
    CTRL -->|MMIO| REG["SPI peripheral registers + FIFO"]
    REG -->|MOSI/SCLK/CS| LCD["ST7789 command decoder / GRAM"]
    GP -->|electrical DC/RST| LCD
    LCD --> PIX["LCD panel scanning / pixels"]
  end
  DONE -->|return bytes| APP
  NOOP -->|return 0| APP
  ERR -->|log, resync, whole-frame retry if safe| APP
  classDef own fill:#302b19,stroke:#FACC15,color:#fff
  classDef cfg fill:#172f30,stroke:#22D3C5,color:#fff
  classDef stock fill:#25272c,stroke:#858991,color:#fff
  class MOD,DRAW,BUF,SER,SYSC,ZERO,NOOP,VALID,COPY,LOCK,WIN,RAMWR,CH,CHECK,DONE,ERR,PROBE own
  class DT cfg
  class SDL,VFS,CORE,CTRL,GP,REG,LCD,PIX stock
```

## Event loop và UI
[Nguồn 06_application.mmd](../diagrams/06_application.mmd)

```mermaid
flowchart TD
  START["Initialize selected backend / graphics / app"] --> INIT["Read initial state<br/>suppress held keys until release if needed"]
  INIT --> NEXT["Compute next monotonic deadline<br/>refresh, timer, hold/repeat, metrics"]
  NEXT --> WAIT["wait_input(timeout)<br/>Pi poll / SDL wait"]
  WAIT --> EVENT{"Result"}
  EVENT -->|ready| READ["Read current stable snapshot"]
  EVENT -->|timeout| TICK["No new input"]
  EVENT -->|quit/stop| END["Graceful shutdown / close resources"]
  EVENT -->|error| ERR["Log + bounded retry or stop"]
  ERR -->|retry| INIT
  ERR -->|stop| END
  READ --> RESYNC{"Stall / screen transition?"}
  RESYNC -->|yes| DROP["Resync state<br/>discard stale action; block held keys"]
  RESYNC -->|no| DELTA["Compare old/new<br/>update press/release timestamps"]
  DROP --> TIMER["Check monotonic deadlines every loop"]
  DELTA --> TIMER
  TICK --> TIMER
  TIMER --> POLICY["Chỉ hướng repeat<br/>hold 500 ms, interval 33 ms ban đầu"]
  POLICY --> MENU["Menu / navigation"]
  POLICY --> MON["System Monitor"]
  POLICY --> CLK["Clock / Stopwatch / Countdown"]
  POLICY --> TEST["Hardware Test<br/>nhấn RETURN để kiểm, giữ 2 s để thoát"]
  MENU --> DIRTY{"UI dirty?"}
  MON --> DIRTY
  CLK --> DIRTY
  TEST --> DIRTY
  DIRTY -->|no| NEXT
  DIRTY -->|yes| DRAW["Draw latest framebuffer from UI state"] --> PRESENT["present(frame)<br/>Pi synchronous / SDL window"]
  PRESENT -->|success| NEXT
  PRESENT -->|error| ERR
  classDef own fill:#302b19,stroke:#FACC15,color:#fff
  class START,INIT,NEXT,WAIT,EVENT,READ,TICK,END,ERR,RESYNC,DROP,DELTA,TIMER,POLICY,MENU,MON,CLK,TEST,DIRTY,DRAW,PRESENT own
```

## Backend abstraction và metrics
[Nguồn 07_backend_metrics.mmd](../diagrams/07_backend_metrics.mmd)

```mermaid
flowchart TB
  subgraph C["Common application core — C"]
    UI["Menu / module state"]
    EV["Input policy + event loop"]
    GR["RGB565 graphics"]
    API["Platform API: init / wait / state / present<br/>metrics / time / shutdown"]
    UI --> GR --> API
    API --> EV --> UI
  end
  API -->|build target PI| PI["Pi backend (ARM64 Linux)"]
  API -->|build target DESKTOP| DE["Desktop backend (x86-64)"]
  PI <-->|read/poll 1B| B["/dev/project_buttons"]
  PI -->|write 153600 B| L["/dev/project_lcd"]
  PI <-->|metrics / time| OS["Linux kernel user-facing APIs"]
  OS --> STAT["/proc/stat → CPU deltas"]
  OS --> MEM["/proc/meminfo → MemAvailable"]
  OS --> TEMP["/sys/class/thermal → temp"]
  OS --> FS["statvfs → root storage"]
  OS --> UP["/proc/uptime + uname"]
  OS --> TM["REALTIME wall clock<br/>MONOTONIC durations"]
  DE <-->|keydown/up; focus; quit| KEYS["SDL2 keyboard → logical 6 bits"]
  DE -->|texture/render| WIN["SDL2 virtual TFT window"]
  DE <-->|validity flags / time| MOCK["Host adapter or labeled simulated metrics"]
  classDef own fill:#302b19,stroke:#FACC15,color:#fff
  classDef stock fill:#25272c,stroke:#858991,color:#fff
  class UI,EV,GR,API,PI,DE own
  class B,L,OS,STAT,MEM,TEMP,FS,UP,TM,KEYS,WIN,MOCK stock
```

## Cross build, module → built-in
[Nguồn 08_build_module.mmd](../diagrams/08_build_module.mmd)

```mermaid
flowchart TD
  SURVEY["T04a khảo sát + T03b log stock USB boot"] --> G1["T04b / G1 khóa môi trường"]
  G1 --> SRC["Pinned Raspberry Pi Linux commit"] --> CFG["ARCH=arm64<br/>bcm2711_defconfig + reviewed fragment"]
  G1 --> TOOL
  TOOL["Pinned aarch64-linux-gnu toolchain<br/>host Linux or WSL2"] --> KB["Kbuild / GNU Make"]
  CFG -->|.config| KB
  SRC --> BASE["Base board DTS"] --> DTC["DTC via kernel build"] --> DTS["Board DTB"]
  G2["G2 chốt DT và điều kiện driver theo UAPI LOCKED"] --> DT["Custom overlay source"]
  DT --> DTBO["Build DTBO theo binding đã duyệt"]
  DTBO --> TEST
  G2 --> BUTTON
  G2 --> LCD
  KB --> IMG["Image (kernel8.img/custom)"]
  KB --> MOD["modules + release + headers + Module.symvers"]
  IMG --> PKG["Matched boot/deploy manifest"]
  DTS --> PKG
  MOD --> PKG
  PKG --> BOOT["M2 deploy on intended USB<br/>backup then boot verified release"]
  MOD --> CTX["Exact external-module build context"]
  CTX --> BUTTON["Button source + Kbuild"]
  CTX --> LCD["LCD source + Kbuild"]
  BUTTON --> KO["Two matching .ko"]
  LCD --> KO
  BOOT --> TEST["Install/load .ko; probe and CLI test"]
  KO --> TEST
  TEST --> OK{"Both modules pass?"}
  OK -->|no| FIX["Owner fixes module; rebuild/test"] --> CTX
  OK -->|yes| PATCH["In-tree integration<br/>Kconfig + Kbuild =y"]
  PATCH --> B2["Rebuild Image + matching DT/modules"] --> D2["Deploy, reboot, retest built-in"]
  D2 --> PASS{"Built-in verified?"}
  PASS -->|yes| RELEASE["Advanced release + report evidence"]
  PASS -->|no| BACK["Rollback known-good .ko release"]
  classDef own fill:#302b19,stroke:#FACC15,color:#fff
  classDef cfg fill:#172f30,stroke:#22D3C5,color:#fff
  class SRC,TOOL,CFG,KB,DTC,CTX,PKG,BOOT,D2 cfg
  class DT,DTS,IMG,MOD,BUTTON,LCD,KO,TEST,PATCH,B2,RELEASE,FIX,BACK own
```

## Owner và hợp đồng bàn giao
[Nguồn 09_handoffs.mmd](../diagrams/09_handoffs.mmd)

```mermaid
flowchart LR
  M1["M1 Hardware + Button driver"]
  M2["M2 Boot + deployment + integration"]
  M3["M3 Kernel + build + DT"]
  M4["M4 ST7789 driver"]
  M5["M5 Application + graphics"]
  SPEC["Validated pinout + electrical + LCD data"]
  ABI["Q09 UAPI LOCKED, G2 xác minh chi tiết<br/>Button u8 / LCD frame / backend"]
  CTX["G1 pin phiên bản, G3 xác minh build context"]
  BUNDLE["Image + DT + matching modules"]
  TESTB["Button .ko + CLI evidence"]
  TESTL["LCD .ko + CLI evidence"]
  APP["SDL desktop + ARM64 app + tests"]
  PI["One shared Pi + USB<br/>M2 điều phối lịch theo Q14 PROPOSED"]
  PR["Git feature branches + PR<br/>review interface changes"]
  REL["Integration release + rollback + report"]
  M1 --> SPEC
  M4 --> SPEC
  SPEC --> M3
  SPEC --> M4
  M1 --> ABI
  M4 --> ABI
  M5 --> ABI
  ABI --> M1
  ABI --> M4
  ABI --> M5
  M3 --> CTX --> M1
  CTX --> M4
  M3 --> BUNDLE --> M2
  M1 --> TESTB --> M2
  M4 --> TESTL --> M2
  M5 --> APP --> M2
  M2 --> STOCK["T03a quyền Pi/USB riêng → T03b stock boot"]
  STOCK -->|OS/boot logs trước G1| M3
  M2 <-->|deploy / logs| PI
  M2 --> REL
  M1 --> PR
  M2 --> PR
  M3 --> PR
  M4 --> PR
  M5 --> PR
  PR --> REL
  REL -. failure: owner fixes .-> M1
  REL -. failure: owner fixes .-> M4
  REL -. failure: owner fixes .-> M5
  classDef own fill:#302b19,stroke:#FACC15,color:#fff
  classDef cfg fill:#172f30,stroke:#22D3C5,color:#fff
  class M1,M2,M3,M4,M5,TESTB,TESTL,APP,REL own
  class SPEC,ABI,CTX,BUNDLE,PR cfg
```

## Dependency và gate
[Nguồn 10_gates.mmd](../diagrams/10_gates.mmd)

```mermaid
flowchart TD
  G0["G0 đã duyệt phạm vi và kiến trúc"]
  G0 --> HW["T01/T02 Khảo sát hardware, schematic và pinout"]
  G0 --> PRE["T03a Xác nhận quyền dùng Pi và USB riêng, nhận diện USB, backup"]
  G0 --> ENV["T04a Khảo sát OS, kernel, host và toolchain"]
  G0 --> DESK["T08 Phần desktop độc lập, theo scope được duyệt"]
  PRE --> STOCK["T03b Stock USB boot + log OS, rootfs, SSH"]
  ENV -->|image để thử| STOCK
  ENV --> LOCK["T04b Đối chiếu dữ liệu và khóa manifest"]
  STOCK --> LOCK
  LOCK --> G1["G1 Khóa phiên bản và môi trường"]

  G1 --> CONTRACT["T05 Review UAPI LOCKED, pinout, geometry, DT và backend"]
  HW -->|dữ liệu cho contract liên quan| CONTRACT
  REQ["Q01 Xác nhận của giảng viên cho driver"] -->|phần contract driver| CONTRACT
  CONTRACT --> G2["G2 Duyệt Interface Contract"]
  G1 --> KB["T06 Build kernel baseline và xuất context"]
  KB --> DEPLOY["T07 Boot custom baseline và kiểm tra rollback"]
  STOCK --> DEPLOY
  DEPLOY --> G3["G3 Nền tảng target"]
  G2 --> B["T09 Button Driver"]
  G2 --> L["T10 LCD Driver"]
  G2 --> DT["T11 Overlay"]
  KB -->|context để build| B
  KB -->|context để build| L
  KB -->|context để build| DT
  G2 --> APP["T08/T14 SDL mock và chức năng theo contract"]
  DESK --> APP
  G2 --> PIAPP["T15 Pi backend và app ARM64"]
  G1 --> PIAPP
  APP --> PIAPP
  G3 --> TEST["T12/T13 Test module độc lập"]
  HW --> TEST
  B --> TEST
  L --> TEST
  DT --> TEST
  TEST --> G4{"G4 Hai module đạt?"}
  G4 -->|chưa| FIX["Owner sửa và chạy lại"] --> TEST
  G4 -->|đạt| I["T16 Tích hợp Pi chạy thủ công"]
  PIAPP --> I
  I --> G5{"G5 MVP ổn định?"}
  G5 -->|chưa| BUG["Sửa theo owner và giữ rollback"] --> I
  G4 -->|đạt| BUILTIN["T17 Chuẩn bị built-in"]
  G5 -->|đạt| ADV["T18/T19 Deploy built-in, systemd và regression"]
  BUILTIN --> ADV
  ADV --> G6{"G6 Bản nâng cao đạt?"}
  G6 -->|đạt| FREEZE["T20 / G7 Freeze, report và demo"]
  G6 -->|chưa| FALL["Dùng demo module ổn định và ghi giới hạn"] --> FREEZE
  G5 -. sau khi P0 ổn định .-> EXTRA["T22/T23 Partial update hoặc game tùy chọn"]
```

## Truy vết tới bit/thanh ghi
[Nguồn 11_register_learning.mmd](../diagrams/11_register_learning.mmd)

```mermaid
flowchart LR
  subgraph G["GPIO — trace from source/API to bit (learning only)"]
    DT["DT phandle + flags"] --> DESC["gpiod_get / gpiod_get_value"]
    DESC --> GL["gpiolib / gpiochip callbacks"] --> PC["BCM pinctrl/GPIO controller driver"]
    PC --> MM["MMIO mapping / readl / writel"]
    MM --> FSEL["GPFSEL: 3 bits per GPIO<br/>BCM17: GPFSEL1 shift 21"]
    MM --> LEV["GPLEV0: bit17 physical level"]
    MM --> EDGE["GPREN / GPFEN / GPEDS<br/>edge detect / status"]
    LEV --> INV["Active-low logical conversion"] --> STATE["u8 stable mask bit0=UP"]
    EDGE --> IRQ["irqchip → generic IRQ → ISR"] --> WORK["Delayed work debounce"] --> DESC
    STATE --> WAKE["generation / wait queue / poll / read"]
  end
  subgraph S["SPI — trace from app to serial bits"]
    PIX["RGB565 red F800 → F8 00"] --> WR["write + ST7789 command/data"]
    WR --> MSG["spi_message / spi_transfer"] --> SDRV["Controller driver chosen by DT"]
    SDRV --> REG["MMIO: control/status, CLK, FIFO"]
    REG --> SHIFT["Clock divider + shift register<br/>IRQ/DMA as actual source uses"]
    SHIFT --> WIRE["MOSI bits / SCLK / CS"] --> GRAM["ST7789 GRAM → scan pixels"]
    WR --> DC["gpiod for DC/RST"] --> GRAM
  end
  NOTE["Do not write existing controller registers directly.<br/>Verify exact BCM2711 register map and pinned source.<br/>ARM64 does not change peripheral register width."]
  NOTE -.-> MM
  NOTE -.-> REG
```

## Network Boot/NFS — DEFERRED, tham khảo
[Nguồn 12_network_optional.mmd](../diagrams/12_network_optional.mmd)

```mermaid
flowchart LR
  subgraph H["Q15 DEFERRED — sơ đồ tham khảo"]
    DHCP["DHCP / dnsmasq<br/>IP + boot info"]
    TFTP["TFTP server<br/>Pi boot files, not laptop boot"]
    NFS["NFS export<br/>separate Pi arm64 rootfs"]
  end
  subgraph P["Raspberry Pi 4"]
    E["EEPROM bootloader"]
    K["Linux kernel in RAM"]
    APP["systemd + application"]
    USB["USB boot files / rootfs"]
    E -->|USB boot P0| USB --> K
    K -->|mount USB root P0| USB
    K --> APP
  end
  E <-->|DHCP boot stage| DHCP
  E <-->|TFTP boot stage| TFTP
  TFTP -->|kernel + DT| K
  K <-->|NFS root runtime if configured| NFS
  NOTE["Q15 DEFERRED, ngoài G0–G7 và P0/P1.<br/>Network Boot và Network FS độc lập.<br/>NFS root requires live server; USB root can be independent.<br/>Do not start DHCP on shared school LAN."]
  NOTE -.-> NFS
```
