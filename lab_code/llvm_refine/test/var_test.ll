
; ModuleID = 'expr'
source_filename = "expr"

@0 = private unnamed_addr constant [14 x i8] c"expr val: %d\0A\00", align 1
@1 = private unnamed_addr constant [14 x i8] c"expr val: %d\0A\00", align 1
@2 = private unnamed_addr constant [14 x i8] c"expr val: %d\0A\00", align 1
@3 = private unnamed_addr constant [14 x i8] c"expr val: %d\0A\00", align 1

declare i32 @printf(ptr, ...)

define i32 @main() {
entry:
  %a = alloca i32, align 4
  %0 = call i32 (ptr, ...) @printf(ptr @0, ptr %a)
  store i32 1, ptr %a, align 4
  %1 = call i32 (ptr, ...) @printf(ptr @1, i32 1)
  %b = alloca i32, align 4
  %2 = call i32 (ptr, ...) @printf(ptr @2, ptr %b)
  %a1 = load i32, ptr %a, align 4
  %a2 = load i32, ptr %a, align 4
  %a3 = load i32, ptr %a, align 4
  %multmp = mul nsw i32 %a2, %a3
  %addtmp = add nsw i32 %a1, %multmp
  store i32 %addtmp, ptr %b, align 4
  %3 = call i32 (ptr, ...) @printf(ptr @3, i32 %addtmp)
  ret i32 0
}