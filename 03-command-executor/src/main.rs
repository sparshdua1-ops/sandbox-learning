use std::env;
use std::process::{self, Command};

fn main()
{
    let args: Vec<String> = env::args().skip(1).collect();
    if args.is_empty()
    {
        eprintln!("Usage: command_executor <command> [args...]");
        process::exit(1);
    }
    let program = &args[0];
    let command_args = &args[1..];
    match Command::new(program)
        .args(command_args)
        .output()
    {
        Ok(output) => {
            println!("Command: {}", program);

            println!(
                "STDOUT:\n{}",
                String::from_utf8_lossy(&output.stdout)
            );
            println!(
                "STDERR:\n{}",
                String::from_utf8_lossy(&output.stderr)
            );
            println!("Success: {}", output.status.success());
            println!("Exit code: {:?}", output.status.code());
            process::exit(output.status.code().unwrap_or(1));
        }
        Err(error) => {
            eprintln!("Execution failed: {}", error);
            process::exit(1);
        }
    }
}