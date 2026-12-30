fn print_length(value: &String)
{
    println!("Length: {}", value.len());
}

fn modify(value: &mut String)
{
    value.push_str(" World");
}

fn main()
{
    let mut s1 = String::from("Hello");
    print_length(&s1);
    modify(&mut s1);
    println!("{}", s1);
    let s2 = s1;
    println!("{}", s2);
}