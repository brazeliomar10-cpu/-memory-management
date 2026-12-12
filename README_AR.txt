مشروع Memory Allocation Simulator (C++ + Web GUI)
==================================================

ماذا يوجد في المشروع؟
- src/main.cpp: خوارزميات إدارة الذاكرة مكتوبة بلغة C++.
- web/index.html: هيكل صفحة البرنامج.
- web/style.css: تصميم الواجهة.
- web/app.js: ربط الأزرار والواجهة بمحرك C++.
- web/memory.js و web/memory.wasm: يتم إنشاؤهما عند البناء باستخدام Emscripten.

المتطلبات:
1) Visual Studio Code.
2) متصفح حديث مثل Google Chrome.
3) Emscripten SDK (emsdk).
4) Python 3 لتشغيل خادم محلي بسيط (غالباً مثبت عندك؛ إن لم يكن، نزّله).

مهم:
Visual Studio Community ليس مطلوباً لتشغيل هذا المشروع.
لا تفتح index.html بالنقر المزدوج؛ شغّله من خلال خادم محلي.

الخطوات على Windows:
--------------------
1) نزّل وثبّت Git for Windows إذا لم يكن مثبتاً:
   https://git-scm.com/download/win

2) افتح CMD أو Terminal، ونفّذ الأوامر التالية واحداً بعد الآخر:

   cd %USERPROFILE%
   git clone https://github.com/emscripten-core/emsdk.git
   cd emsdk
   emsdk.bat install latest
   emsdk.bat activate latest

3) في نفس نافذة CMD فعّل بيئة Emscripten:

   emsdk_env.bat

4) انتقل إلى مجلد المشروع. غيّر المسار حسب المكان الذي فككت فيه ملف ZIP.
   مثال إذا وضعته في Downloads:

   cd %USERPROFILE%\Downloads\Memory_Allocation_Simulator

5) ابنِ ملف C++ إلى WebAssembly:

   emcc src/main.cpp -o web/memory.js -std=c++17 -lembind -O2 -sMODULARIZE=1 -sEXPORT_NAME=createMemoryModule -sENVIRONMENT=web -sALLOW_MEMORY_GROWTH=1

   بعد نجاح الأمر، ستجد داخل مجلد web ملفين جديدين:
   memory.js و memory.wasm

6) شغّل خادماً محلياً من مجلد web:

   cd web
   python -m http.server 8000

7) افتح Chrome واكتب:
   http://localhost:8000

كل مرة تريد تشغيل البرنامج لاحقاً:
----------------------------------
- افتح CMD.
- ادخل إلى مجلد emsdk وشغّل:
  emsdk_env.bat
- ادخل إلى مجلد المشروع وشغّل أمر emcc مرة أخرى فقط إذا عدّلت main.cpp.
- ادخل إلى مجلد web وشغّل:
  python -m http.server 8000
- افتح http://localhost:8000

طريقة الاستخدام:
----------------
1) اكتب حجم الذاكرة بالكيلوبايت، مثلاً 1000.
2) اختر First Fit أو Best Fit أو Worst Fit.
3) اكتب اسم العملية، مثلاً P1، وحجمها، مثلاً 200.
4) اضغط Allocate process.
5) راقب البلوكات والإحصائيات والجدول.
6) اضغط Deallocate بجانب أي Process لتحرير مساحتها.
7) جرّب خوارزمية مختلفة بعد Reset للمقارنة.

ملاحظات:
--------
- هذا Simulator تعليمي، وليس أداة تتحكم في RAM الحقيقية أو نظام التشغيل.
- الذاكرة تبدأ كمساحة واحدة حرة (Dynamic Partitioning).
- عند تحرير Process، يتم دمج المساحات الحرة المتجاورة.
- لو ظهر أن emcc غير معروف، فهذا يعني أن emsdk_env.bat لم يتم تشغيله في نافذة CMD الحالية.
- اترك نافذة الخادم مفتوحة أثناء استخدام الموقع.
