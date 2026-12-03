use std::process::Command;
use std::str::FromStr;

fn make(width: usize, compiler: &str) {
    Command::new("make")
        .arg("clean")
        .output()
        .expect("make clean failed");
    Command::new("make")
        .arg(format!("CC={compiler}"))
        .arg(format!("WIDTH={width}"))
        .output()
        .expect("make failed");
}

#[must_use]
fn run(binary: &str, input_len: usize) -> f32 {
    f32::from_str(
        str::from_utf8(
            &Command::new(format!("./{binary}"))
                .arg(format!("{input_len}"))
                .output()
                .unwrap()
                .stdout,
        )
        .unwrap()
        .trim_ascii(),
    )
    .unwrap()
}

fn median_of_runs(binary: &str, input_len: usize) -> f32 {
    let mut runs = Vec::new();
    for _ in 0..9 {
        runs.push(run(binary, input_len));
    }
    runs.sort_by(f32::total_cmp);
    runs[runs.len() / 2]
}

fn main() {
    println!("compiler,width,input_len,len_ratio,cpy_ratio");
    for compiler in ["clang", "gcc"] {
        for log_width in 0..10 {
            let width = 1 << log_width;
            make(width, compiler);
            for log_input_len in 0..25 {
                let input_len = 1 << log_input_len;
                let len_ratio = median_of_runs("len", input_len);
                let cpy_ratio = median_of_runs("cpy", input_len);
                println!("{compiler},{width},{input_len},{len_ratio},{cpy_ratio}");
            }
        }
    }
}
