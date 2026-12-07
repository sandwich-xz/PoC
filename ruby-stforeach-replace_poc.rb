# Ruby 4.1.0-dev: SIGSEGV / ASAN heap-use-after-free in st_general_foreach.
# system(env) iterates env with raw st_foreach (rb_hash_stlike_foreach,
# process.c rb_check_exec_env). The env value's #to_str calls Hash#replace
# with a small hash, demoting the st_table to an ar_table while the
# iteration is inside the callback; the follow-up store/delete leaves the
# ar_table fields that overlay the embedded st_table nonzero. st_general_foreach
# then continues/retries with a stale table view and crashes.
env = Hash.new(capacity: 32)
val = Object.new
val.define_singleton_method(:to_str) do
  env.replace({"X" => "1"})
  env["Y"] = "2"
  env.delete("X")
  ""
end
env["A"] = val
system(env, "/bin/true")
