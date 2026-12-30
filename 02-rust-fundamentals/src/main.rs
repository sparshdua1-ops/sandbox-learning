struct CommandConfig
{
    program: String,
    args: Vec<String>,
}

enum ExecutionStatus
{
    Success,
    Failure(i32),
}

fn parse_number(value: &str) -> Result<i32, std::num::ParseIntError>
{
    value.parse::<i32>()
}

fn main()
{
    let config = CommandConfig
    {
        program: String::from("ls"),
        args: vec![String::from("-l")],
    };

    println!("Program: {}", config.program);
    println!("Arguments: {:?}", config.args);
    let status = ExecutionStatus::Failure(1);
    match status
    {
        ExecutionStatus::Success => println!("Success"),
        ExecutionStatus::Failure(code) => {
            println!("Failed with code {}", code);
        }
    }
    match parse_number("abc")
    {
        Ok(number) => println!("Number: {}", number),
        Err(error) => println!("Error: {}", error),
    }
}