define i32 @main() {
entry:
  %addtmp = add i32 2, 3
  %cond = icmp ne i32 %addtmp, 0
  br i1 %cond, label %then, label %else

then:                                             ; preds = %entry
  %subtmp = sub i32 4, 1
  br label %ifcont

else:                                             ; preds = %entry
  %addtmp1 = add i32 5, 1
  br label %ifcont

ifcont:                                           ; preds = %else, %then
  %PHItmp = phi i32 [ %subtmp, %then ], [ %addtmp1, %else ]
  ret i32 %PHItmp
}
