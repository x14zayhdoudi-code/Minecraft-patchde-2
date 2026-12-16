# Minecraft-patchde-2
نسخت منكرفت لا شدرط
# ArtX Ray Mobile

تطبيق Android تجريبي لفحص دعم Vulkan Ray Tracing وتجهيز محور تطور لمحرك رسومي أصلي.

## ما يفعله التطبيق الآن

- يتحقق من توفر Vulkan.
- يعرض معلومات محرك الرسوم ونسخة Vulkan API.
- يفحص امتدادات:
  - `VK_KHR_acceleration_structure`
  - `VK_KHR_ray_tracing_pipeline`
  - `VK_KHR_deferred_host_operations`
- يطلب Fallback تلقائي إلى الإضاءة التقليدية إذا كانت امتدادات تتبع الأشعة غير متاحة.

هذا إصدار تشخيصي، وليس نسخة Minecraft ولا يوفر تتبع أشعة كاملاً بعد.

## المتطلبات

- Android 10 أو أحدث، ومعمارية `arm64-v8a`.
- Android Studio 2024.2 أو أحدث.
- Android SDK Platform 35.
- Android NDK 27.2.12479018.
- CMake 3.22.1.
- محرك Android أو هاتف جهاز GPU يدعم Vulkan 1.1 وما بعده.

## البناء والتشغيل

1. افتح مجلد المشروع في Android Studio.
2. اسمح بتثبيت SDK وNDK وCMake عند الطلب.
3. اختر جهازًا فعليًا يدعم Vulkan وفعّل وضع المطور/USB debugging.
4. شغّل التكوين `app`.

من الطرفية، بعد إعداد `ANDROID_HOME` وSDK:

```bash
./gradlew assembleDebug
```
