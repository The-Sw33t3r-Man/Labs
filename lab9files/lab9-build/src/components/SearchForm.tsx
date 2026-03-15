import React, { useState } from "react";
import "../styles/SearchForm.css";

interface prop{
  search : (name: string)=>void
}

export default function SearchForm({search}:prop) {
  const [text, setText] = useState<string>("");
  const handleChange = (e: React.ChangeEvent<HTMLInputElement>)=>{
    setText(e.target.value)
  }

  const handleSubmit = (e : React.FormEvent<HTMLFormElement>)=>{
    e.preventDefault()
    search(text)

    setText("")

  }

  return (
    <form className="SearchForm" onSubmit={(e)=>handleSubmit(e)}>
      <input 
      type="text"
      value={text}
      onChange={handleChange} />
      <button>Find Contacts!</button>
    </form>
  );
}
